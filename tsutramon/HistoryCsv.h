// HistoryCsv.h - logic thuần cho "Xuất lịch sử lưu lượng ra CSV" (P10).
//
// Tính năng miễn phí, chạy hoàn toàn trên máy: người dùng chọn nơi lưu, ứng dụng ghi một tệp CSV từ lịch sử
// lưu lượng đang có trong bộ nhớ. Không gửi dữ liệu đi đâu (ADR-0002, PRIVACY.md).
// Header này KHÔNG phụ thuộc MFC/Win32 để kiểm thử tự động được (tests/HistoryCsvTests.cpp);
// phần giao diện (hộp thoại lưu tệp, ghi tệp) ở CHistoryTrafficDlg.
//
// Định dạng (RFC 4180, mở được bằng Excel/LibreOffice/Google Trang tính):
//   - Mã hoá UTF-8 có BOM (Excel trên Windows mới nhận đúng tiếng Việt), xuống dòng CRLF.
//   - Hàng tiêu đề (chữ theo ngôn ngữ giao diện) + mỗi ngày một hàng, xếp tăng dần theo ngày.
//   - Ngày dạng ISO 8601 YYYY-MM-DD; lưu lượng là số nguyên KB (1 KB = 1024 byte, đúng đơn vị ứng dụng lưu).
//   - Ngày "không phân biệt tải lên/tải xuống" (bản ghi cũ, mixed): để trống hai cột tải lên/tải xuống,
//     chỉ ghi cột tổng.
//   - Ô văn bản (chỉ có ở hàng tiêu đề) được bọc ngoặc kép khi cần và chặn chèn công thức (CSV injection).

#pragma once
#include <algorithm>
#include <cstdint>
#include <string>
#include <vector>

namespace HistoryCsv
{
    struct Row
    {
        int year{};
        int month{};
        int day{};
        std::uint64_t up_kb{};
        std::uint64_t down_kb{};
        bool mixed{};               // true: up_kb vô nghĩa, down_kb là tổng của ngày
    };

    struct Header
    {
        std::string date;           // UTF-8
        std::string upload;
        std::string download;
        std::string total;
    };

    inline bool IsLeapYear(int year)
    {
        return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
    }

    // Ngày hợp lệ theo lịch Gregory, năm 1970-9999 (tệp lịch sử hỏng có thể chứa rác).
    inline bool IsValidDate(int year, int month, int day)
    {
        static const int kDays[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
        if (year < 1970 || year > 9999 || month < 1 || month > 12 || day < 1)
            return false;
        int max_day = kDays[month - 1];
        if (month == 2 && IsLeapYear(year))
            max_day = 29;
        return day <= max_day;
    }

    // Tổng lưu lượng của ngày; cộng bão hoà để dữ liệu hỏng không làm tràn số.
    inline std::uint64_t TotalKb(const Row& row)
    {
        if (row.mixed)
            return row.down_kb;
        const std::uint64_t kMax = ~std::uint64_t{ 0 };
        return (row.up_kb > kMax - row.down_kb) ? kMax : row.up_kb + row.down_kb;
    }

    // Một ô văn bản theo RFC 4180 + chặn chèn công thức: ô bắt đầu bằng = + - @ TAB CR thì thêm ' ở đầu,
    // ô có dấu phẩy/ngoặc kép/xuống dòng/' thêm vào thì bọc ngoặc kép và nhân đôi ngoặc kép bên trong.
    inline std::string EscapeField(const std::string& value)
    {
        std::string text = value;
        if (!text.empty())
        {
            const char first = text[0];
            if (first == '=' || first == '+' || first == '-' || first == '@' || first == '\t' || first == '\r')
                text.insert(text.begin(), '\'');
        }
        const bool needs_quotes = text.find_first_of(",\"\r\n") != std::string::npos || text != value;
        if (!needs_quotes)
            return text;
        std::string out = "\"";
        for (char ch : text)
        {
            if (ch == '"')
                out += '"';
            out += ch;
        }
        out += '"';
        return out;
    }

    inline std::string FormatDate(int year, int month, int day)
    {
        char buff[16]{};
        const int y = year, m = month, d = day;
        // Đã kiểm IsValidDate nên y có đúng 4 chữ số.
        buff[0] = static_cast<char>('0' + y / 1000 % 10);
        buff[1] = static_cast<char>('0' + y / 100 % 10);
        buff[2] = static_cast<char>('0' + y / 10 % 10);
        buff[3] = static_cast<char>('0' + y % 10);
        buff[4] = '-';
        buff[5] = static_cast<char>('0' + m / 10);
        buff[6] = static_cast<char>('0' + m % 10);
        buff[7] = '-';
        buff[8] = static_cast<char>('0' + d / 10);
        buff[9] = static_cast<char>('0' + d % 10);
        return std::string(buff, 10);
    }

    struct Result
    {
        std::string content;        // nội dung tệp (byte), ghi nguyên văn ở chế độ nhị phân
        std::size_t rows_written{};
        std::size_t rows_skipped{}; // ngày không hợp lệ
    };

    // Dựng nội dung CSV. Hàng trùng ngày (không xảy ra với tệp lịch sử bình thường) được giữ nguyên thứ tự gốc.
    inline Result Build(std::vector<Row> rows, const Header& header)
    {
        Result result;
        const auto invalid = [](const Row& r) { return !IsValidDate(r.year, r.month, r.day); };
        const std::size_t before = rows.size();
        rows.erase(std::remove_if(rows.begin(), rows.end(), invalid), rows.end());
        result.rows_skipped = before - rows.size();
        std::stable_sort(rows.begin(), rows.end(), [](const Row& a, const Row& b) {
            if (a.year != b.year) return a.year < b.year;
            if (a.month != b.month) return a.month < b.month;
            return a.day < b.day;
        });

        std::string& out = result.content;
        out.reserve(64 + rows.size() * 48);
        out += "\xEF\xBB\xBF";
        out += EscapeField(header.date) + ',' + EscapeField(header.upload) + ',' + EscapeField(header.download)
            + ',' + EscapeField(header.total) + "\r\n";
        for (const Row& r : rows)
        {
            out += FormatDate(r.year, r.month, r.day);
            out += ',';
            if (!r.mixed)
                out += std::to_string(r.up_kb);
            out += ',';
            if (!r.mixed)
                out += std::to_string(r.down_kb);
            out += ',';
            out += std::to_string(TotalKb(r));
            out += "\r\n";
        }
        result.rows_written = rows.size();
        return result;
    }

    // Tên tệp gợi ý: TsuTramon-history-YYYY-MM-DD.csv (ngày xuất). Ngày lạ => không kèm ngày.
    inline std::string DefaultFileName(int year, int month, int day)
    {
        if (!IsValidDate(year, month, day))
            return "TsuTramon-history.csv";
        return "TsuTramon-history-" + FormatDate(year, month, day) + ".csv";
    }
}
