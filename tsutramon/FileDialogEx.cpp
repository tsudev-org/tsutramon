#include "stdafx.h"
#include "FileDialogEx.h"
#include <sstream>
#include <thread>

CFileDialogEx::CFileDialogEx(BOOL bOpenFileDialog, LPCWSTR lpszDefExt, LPCWSTR lpszFilter)
    : m_bOpenFileDialog(bOpenFileDialog)
{
    if (lpszDefExt)
        m_defExt = lpszDefExt;
    if (lpszFilter)
        ParseFilter(lpszFilter);
}

CFileDialogEx::~CFileDialogEx()
{
}

void CFileDialogEx::SetFileName(LPCWSTR lpszFileName)
{
    m_fileName = lpszFileName ? lpszFileName : L"";
}

int CFileDialogEx::ShowOnCurrentThread(HWND hWndOwner)
{
    IFileDialog* pFileDialog = nullptr;
    HRESULT hr = CoCreateInstance(m_bOpenFileDialog ? CLSID_FileOpenDialog : CLSID_FileSaveDialog, NULL, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&pFileDialog));
    if (FAILED(hr) || pFileDialog == nullptr)
        return -1;

    // Thiết lập tùy chọn hộp thoại
    DWORD dwOptions = 0;
    pFileDialog->GetOptions(&dwOptions);
    dwOptions |= FOS_FORCEFILESYSTEM;   // Chỉ các mục của hệ thống tệp
    if (m_bOpenFileDialog)
        dwOptions |= FOS_FILEMUSTEXIST;     // Khi mở tệp thì tệp phải tồn tại
    else
        dwOptions |= FOS_OVERWRITEPROMPT | FOS_PATHMUSTEXIST | FOS_NOCHANGEDIR;     // Lưu: hỏi trước khi ghi đè
    pFileDialog->SetOptions(dwOptions);

    // Phần mở rộng mặc định, bộ lọc, tên tệp gợi ý
    if (!m_defExt.empty())
        pFileDialog->SetDefaultExtension(m_defExt.c_str());
    std::vector<COMDLG_FILTERSPEC> filterSpecs;
    for (size_t i = 0; i < m_filterDescriptions.size() && i < m_filterSpecsStrings.size(); i++)
        filterSpecs.push_back(COMDLG_FILTERSPEC{ m_filterDescriptions[i].c_str(), m_filterSpecsStrings[i].c_str() });
    if (!filterSpecs.empty())
        pFileDialog->SetFileTypes(static_cast<UINT>(filterSpecs.size()), filterSpecs.data());
    if (!m_fileName.empty())
        pFileDialog->SetFileName(m_fileName.c_str());

    // Hiển thị hộp thoại
    int result = -1;
    hr = pFileDialog->Show(hWndOwner);
    if (SUCCEEDED(hr))
    {
        // Lấy đường dẫn tệp đã chọn
        result = 0;
        IShellItem* pItem = nullptr;
        if (SUCCEEDED(pFileDialog->GetResult(&pItem)) && pItem != nullptr)
        {
            PWSTR pszFilePath = nullptr;
            if (SUCCEEDED(pItem->GetDisplayName(SIGDN_FILESYSPATH, &pszFilePath)) && pszFilePath != nullptr)
            {
                m_filePath = pszFilePath;
                CoTaskMemFree(pszFilePath);
                result = 1;
            }
            pItem->Release();
        }
    }
    pFileDialog->Release();
    return result;
}

int CFileDialogEx::DoModal(HWND hWndOwner)
{
    m_filePath.clear();

    APTTYPE apt_type{};
    APTTYPEQUALIFIER apt_qualifier{};
    const bool is_sta = SUCCEEDED(CoGetApartmentType(&apt_type, &apt_qualifier))
        && (apt_type == APTTYPE_STA || apt_type == APTTYPE_MAINSTA);
    if (is_sta)
        return ShowOnCurrentThread(hWndOwner);

    // Luồng hiện tại là MTA (hoặc chưa khởi tạo COM): chạy hộp thoại trên luồng STA riêng.
    // Hộp thoại vẫn modal với cửa sổ cha (Show vô hiệu hoá cửa sổ cha); luồng gọi tiếp tục xử lý thông điệp tới khi xong.
    int result = -1;
    std::thread worker([&]() {
        const HRESULT co = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
        if (SUCCEEDED(co))
        {
            result = ShowOnCurrentThread(hWndOwner);
            CoUninitialize();
        }
    });
    HANDLE handle = worker.native_handle();
    bool quit = false;
    int quit_code = 0;
    for (;;)
    {
        const DWORD wait = MsgWaitForMultipleObjectsEx(1, &handle, INFINITE, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        if (wait != WAIT_OBJECT_0 + 1)
            break;          // luồng đã xong (hoặc lỗi chờ)
        MSG msg;
        while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
        {
            if (msg.message == WM_QUIT)
            {
                quit = true;        // giữ lại, trả cho vòng lặp chính sau khi hộp thoại đóng
                quit_code = static_cast<int>(msg.wParam);
                continue;
            }
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }
    worker.join();
    if (quit)
        PostQuitMessage(quit_code);
    return result;
}

std::wstring CFileDialogEx::GetPathName() const
{
    return m_filePath;
}

std::wstring CFileDialogEx::GetFileName() const
{
    // Lấy tên tệp
    size_t pos = m_filePath.find_last_of(L"\\");
    if (pos != std::wstring::npos) {
        return m_filePath.substr(pos + 1);
    }
    return m_filePath;
}

void CFileDialogEx::ParseFilter(LPCWSTR lpszFilter)
{
    m_filterDescriptions.clear();
    m_filterSpecsStrings.clear();

    // Dùng | để tách chuỗi bộ lọc ("Mô tả|*.ext|Mô tả 2|*.a;*.b||")
    std::wstringstream filterStream(lpszFilter);
    std::wstring description, spec;

    while (std::getline(filterStream, description, L'|'))
    {
        if (std::getline(filterStream, spec, L'|') && !description.empty() && !spec.empty())
        {
            m_filterDescriptions.push_back(description);
            m_filterSpecsStrings.push_back(spec);
        }
    }
}
