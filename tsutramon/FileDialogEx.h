#pragma once
#include <string>
#include <vector>

// Hộp thoại Mở/Lưu tệp kiểu Windows Vista trở lên (IFileDialog).
// IFileDialog bắt buộc luồng STA; trên Windows 11 luồng giao diện của ứng dụng là MTA (winrt::init_apartment
// trong CTsuTramonApp) nên gọi thẳng sẽ treo. DoModal tự chạy hộp thoại trên một luồng STA riêng khi cần,
// trong lúc đó luồng gọi vẫn xử lý thông điệp (cửa sổ cha vẫn vẽ lại, không "Not responding").
class CFileDialogEx {
public:
    CFileDialogEx(BOOL bOpenFileDialog, LPCWSTR lpszDefExt = NULL, LPCWSTR lpszFilter = NULL);
    ~CFileDialogEx();

    // Tên tệp gợi ý (hộp thoại Lưu)
    void SetFileName(LPCWSTR lpszFileName);

    // Hiển thị hộp thoại: 1 = đã chọn tệp, 0 = không lấy được đường dẫn, -1 = hủy hoặc lỗi
    int DoModal(HWND hWndOwner = NULL);

    // Lấy đường dẫn và tên tệp đã chọn
    std::wstring GetPathName() const;
    std::wstring GetFileName() const;

private:
    void ParseFilter(LPCWSTR lpszFilter);
    int ShowOnCurrentThread(HWND hWndOwner);     // luồng hiện tại phải là STA

private:
    BOOL m_bOpenFileDialog;
    std::wstring m_defExt;
    std::wstring m_fileName;
    std::wstring m_filePath;
    std::vector<std::wstring> m_filterDescriptions;  // Lưu mô tả bộ lọc
    std::vector<std::wstring> m_filterSpecsStrings;  // Lưu mẫu bộ lọc
};
