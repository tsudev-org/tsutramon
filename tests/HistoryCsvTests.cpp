// Kiểm thử tự động cho logic thuần của "Xuất lịch sử lưu lượng ra CSV" (tsutramon/HistoryCsv.h, P10).
// Build và chạy trong CI (build.yml, job "Kiểm thử C++"); chạy tay:
//   cl /nologo /std:c++17 /EHsc /W4 /WX /utf-8 /sdl /I tsutramon tests\HistoryCsvTests.cpp /Fe:HistoryCsvTests.exe
//   g++ -std=c++17 -Wall -Wextra -Werror -fsanitize=address,undefined -I tsutramon tests/HistoryCsvTests.cpp

#include "HistoryCsv.h"
#include <iostream>

using namespace HistoryCsv;

static int g_failed = 0;
static int g_passed = 0;

static void Check(bool cond, const char* expr, int line)
{
    if (cond)
    {
        g_passed++;
    }
    else
    {
        g_failed++;
        std::cerr << "THAT BAI (dong " << line << "): " << expr << "\n";
    }
}
#define CHECK(x) Check((x), #x, __LINE__)

static const std::string kBom = "\xEF\xBB\xBF";
static const Header kHeader{ "Date", "Upload (KB)", "Download (KB)", "Total (KB)" };
static const std::string kHeaderLine = "Date,Upload (KB),Download (KB),Total (KB)\r\n";

static Row MakeRow(int y, int m, int d, std::uint64_t up, std::uint64_t down, bool mixed = false)
{
    Row r;
    r.year = y;
    r.month = m;
    r.day = d;
    r.up_kb = up;
    r.down_kb = down;
    r.mixed = mixed;
    return r;
}

static void TestValidDate()
{
    CHECK(IsValidDate(2026, 12, 1));
    CHECK(IsValidDate(1970, 1, 1));
    CHECK(IsValidDate(9999, 12, 31));
    CHECK(!IsValidDate(1969, 12, 31));
    CHECK(!IsValidDate(10000, 1, 1));
    CHECK(!IsValidDate(2026, 0, 1));
    CHECK(!IsValidDate(2026, 13, 1));
    CHECK(!IsValidDate(2026, 1, 0));
    CHECK(!IsValidDate(2026, 4, 31));
    CHECK(IsValidDate(2024, 2, 29));        // năm nhuận
    CHECK(!IsValidDate(2026, 2, 29));
    CHECK(!IsValidDate(1900, 2, 29));       // chia hết 100, không nhuận (và < 1970)
    CHECK(IsValidDate(2000, 2, 29));        // chia hết 400, nhuận
    CHECK(!IsValidDate(2100, 2, 29));
    CHECK(!IsValidDate(-5, -1, -1));
}

static void TestEscape()
{
    CHECK(EscapeField("Ngày") == "Ngày");
    CHECK(EscapeField("") == "");
    CHECK(EscapeField("a,b") == "\"a,b\"");
    CHECK(EscapeField("say \"hi\"") == "\"say \"\"hi\"\"\"");
    CHECK(EscapeField("hai\r\ndòng") == "\"hai\r\ndòng\"");
    CHECK(EscapeField("dòng\n") == "\"dòng\n\"");
    // chặn chèn công thức
    CHECK(EscapeField("=1+1") == "\"'=1+1\"");
    CHECK(EscapeField("+cmd") == "\"'+cmd\"");
    CHECK(EscapeField("-2") == "\"'-2\"");
    CHECK(EscapeField("@SUM(A1)") == "\"'@SUM(A1)\"");
    CHECK(EscapeField("\tx") == "\"'\tx\"");
    CHECK(EscapeField("=HYPERLINK(\"x\",\"y\")") == "\"'=HYPERLINK(\"\"x\"\",\"\"y\"\")\"");
    CHECK(EscapeField("a=b") == "a=b");     // chỉ ký tự đầu mới nguy hiểm
}

static void TestFormatDate()
{
    CHECK(FormatDate(2026, 1, 5) == "2026-01-05");
    CHECK(FormatDate(2026, 12, 31) == "2026-12-31");
    CHECK(FormatDate(1970, 1, 1) == "1970-01-01");
}

static void TestTotal()
{
    CHECK(TotalKb(MakeRow(2026, 1, 1, 10, 20)) == 30);
    CHECK(TotalKb(MakeRow(2026, 1, 1, 999, 20, true)) == 20);    // mixed: down là tổng
    const std::uint64_t kMax = ~std::uint64_t{ 0 };
    CHECK(TotalKb(MakeRow(2026, 1, 1, kMax, 1)) == kMax);       // bão hoà, không tràn
    CHECK(TotalKb(MakeRow(2026, 1, 1, kMax - 1, 1)) == kMax);
    CHECK(TotalKb(MakeRow(2026, 1, 1, kMax / 2, kMax / 2)) == kMax - 1);
}

static void TestBuildEmpty()
{
    Result r = Build({}, kHeader);
    CHECK(r.content == kBom + kHeaderLine);
    CHECK(r.rows_written == 0);
    CHECK(r.rows_skipped == 0);
}

static void TestBuildOrderAndFormat()
{
    // Thứ tự trong bộ nhớ của ứng dụng: mới nhất trước.
    std::vector<Row> rows{
        MakeRow(2026, 12, 1, 1024, 2048),
        MakeRow(2026, 11, 30, 0, 0),
        MakeRow(2025, 1, 2, 5, 7, true),
        MakeRow(2026, 2, 10, 18446744073709551615ULL, 0),
    };
    Result r = Build(rows, kHeader);
    const std::string expected = kBom + kHeaderLine
        + "2025-01-02,,,7\r\n"
        + "2026-02-10,18446744073709551615,0,18446744073709551615\r\n"
        + "2026-11-30,0,0,0\r\n"
        + "2026-12-01,1024,2048,3072\r\n";
    CHECK(r.content == expected);
    CHECK(r.rows_written == 4);
    CHECK(r.rows_skipped == 0);
}

static void TestBuildSkipsInvalid()
{
    std::vector<Row> rows{
        MakeRow(2026, 2, 30, 1, 1),
        MakeRow(0, 0, 0, 1, 1),
        MakeRow(2026, 3, 1, 1, 2),
    };
    Result r = Build(rows, kHeader);
    CHECK(r.content == kBom + kHeaderLine + "2026-03-01,1,2,3\r\n");
    CHECK(r.rows_written == 1);
    CHECK(r.rows_skipped == 2);
}

static void TestBuildDuplicateDatesStable()
{
    std::vector<Row> rows{
        MakeRow(2026, 5, 5, 1, 1),
        MakeRow(2026, 5, 4, 9, 9),
        MakeRow(2026, 5, 5, 2, 2),
    };
    Result r = Build(rows, kHeader);
    CHECK(r.content == kBom + kHeaderLine + "2026-05-04,9,9,18\r\n2026-05-05,1,1,2\r\n2026-05-05,2,2,4\r\n");
}

static void TestBuildLocalizedHeader()
{
    // Tiêu đề tiếng Việt (UTF-8) giữ nguyên; tiêu đề lạ có dấu phẩy/công thức được thoát.
    Header vi{ "Ngày", "Tải lên (KB)", "Tải xuống (KB)", "Tổng (KB)" };
    Result r = Build({ MakeRow(2026, 12, 1, 1, 2) }, vi);
    CHECK(r.content == kBom + "Ngày,Tải lên (KB),Tải xuống (KB),Tổng (KB)\r\n2026-12-01,1,2,3\r\n");

    Header bad{ "=cmd|' /C calc'!A0", "a,b", "\"q\"", "" };
    Result r2 = Build({}, bad);
    CHECK(r2.content == kBom + "\"'=cmd|' /C calc'!A0\",\"a,b\",\"\"\"q\"\"\",\r\n");
}

static void TestBuildLarge()
{
    // ~27 năm lịch sử: mọi ngày hợp lệ được ghi, mỗi hàng đúng một CRLF.
    std::vector<Row> rows;
    for (int y = 2000; y <= 2026; y++)
        for (int m = 1; m <= 12; m++)
            for (int d = 1; d <= 31; d++)
                rows.push_back(MakeRow(y, m, d, static_cast<std::uint64_t>(d), static_cast<std::uint64_t>(m)));
    Result r = Build(rows, kHeader);
    std::size_t valid = 0;
    for (const Row& row : rows)
        if (IsValidDate(row.year, row.month, row.day))
            valid++;
    CHECK(r.rows_written == valid);
    CHECK(r.rows_skipped == rows.size() - valid);
    std::size_t crlf = 0;
    for (std::size_t pos = r.content.find("\r\n"); pos != std::string::npos; pos = r.content.find("\r\n", pos + 2))
        crlf++;
    CHECK(crlf == valid + 1);
    CHECK(r.content.find("\n", 0) == r.content.find("\r\n") + 1);
    CHECK(r.content.compare(r.content.size() - 2, 2, "\r\n") == 0);
}

static void TestDefaultFileName()
{
    CHECK(DefaultFileName(2026, 12, 1) == "TsuTramon-history-2026-12-01.csv");
    CHECK(DefaultFileName(2026, 13, 1) == "TsuTramon-history.csv");
}

int main()
{
    TestValidDate();
    TestEscape();
    TestFormatDate();
    TestTotal();
    TestBuildEmpty();
    TestBuildOrderAndFormat();
    TestBuildSkipsInvalid();
    TestBuildDuplicateDatesStable();
    TestBuildLocalizedHeader();
    TestBuildLarge();
    TestDefaultFileName();
    std::cout << "HistoryCsv: " << g_passed << " dat, " << g_failed << " that bai\n";
    return g_failed == 0 ? 0 : 1;
}
