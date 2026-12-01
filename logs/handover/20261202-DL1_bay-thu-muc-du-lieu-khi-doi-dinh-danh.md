# Phiếu DL1 - Bẫy thư mục dữ liệu khi đổi định danh app (tsutramon)

- **Từ**: phiên điều phối tsumind-standards, 02/12/2026 (phát hiện gốc: qulythuchi PR #100/#111) - **Trạng thái**: ĐÓNG 02/12/2026 (phiên tsutramon-41, PR #134; điều phối đã nhận) - phần TM5 còn ràng buộc ở `docs/PLAN.md`
- **Chuẩn**: `.standards/docs/TSUMIND_MIGRATION.md` mục 0.5.1 (bộ quy ước v10.11.0; đồng bộ `.standards/` trước)

## 1. Vấn đề

Đổi định danh tưởng chỉ là chữ thương hiệu làm đổi thư mục dữ liệu ⇒ bản kế tiếp mất cấu hình/khoá/dữ liệu của người dùng. CI không
bắt (test chạy thư mục tạm). Nền tảng repo này: C++/MFC (TrafficMonitor): thư mục cấu hình `%AppData%` + `config.ini` cạnh exe, khoá registry, tên tác vụ khởi động.

## 2. Việc cần làm

- [x] Liệt kê mọi định danh quyết định nơi lưu dữ liệu/cấu hình của app (bảng mục 0.5.1) và so với bản phát hành cuối.
- [x] Nếu PR TM7/D-16 đã/sẽ đổi định danh đó: thêm bước chép lần chạy đầu + test nâng cấp, HOẶC giữ định danh cũ. KHÔNG gộp vào PR
      "đổi chữ thương hiệu".
- [x] Ghi kết quả mục 3, báo phiên điều phối.

## 3. Kết quả (agent repo điền)

Đồng bộ `.standards/` lên v10.11.0. Ứng dụng C++/MFC: nơi lưu KHÔNG suy ra từ `CompanyName`/`ProductName` (VERSIONINFO hiện
`TsuMIND`/`TsuTramon` chỉ để hiển thị); MFC không dùng registry để lưu (`SetRegistryKey` tắt, `TsuTramon.cpp`). Mọi định danh
quyết định nơi lưu khai ở MỘT chỗ `tsutramon/LegacyNames.h` (`kCurrent` + `kLegacyGenerations`), có test `tests/LegacyNamesTests.cpp`.

| Định danh | Bản phát hành cuối 26.12.0101 | Hiện tại (`main`) | Xử lý |
| --- | --- | --- | --- |
| Thư mục `%AppData%\<tên>` (config.ini, history_traffic.dat, error.log, tệp đệm Pro) | `tsutramon` | `tsutramon` | Đã đổi ở 26.11.2401 kèm bước chép lần chạy đầu từ thế hệ cũ (`Common.cpp` `GetAppDataConfigDir` + `ChooseAppDataMigrationSource`, có test); giữ thư mục cũ để hạ cấp |
| Chế độ portable: `config.ini`/`global_cfg.ini` cạnh exe | như nhau | như nhau | Không phụ thuộc tên exe |
| Giá trị Run `HKCU\...\Run` + thư mục tác vụ Task Scheduler | `TsuTramon` / `\TsuTramon` | như nhau | `MigrateLegacyAutoRun` chuyển mọi thế hệ cũ (có test `IsOwnAutoRunTarget`) |
| Mutex 1 thực thể, lớp cửa sổ chính | `TsuTramon-*`, `TsuTramon_r7XZaS4p` | như nhau | Không lưu dữ liệu; bản cũ vẫn bị nhận ra qua `kLegacyGenerations` |
| Tên thư mục skin (khoá `[skin_<tên>]` trong config.ini) | `tsumind_*` | như nhau | `MigrateSkinName` đọc `tsudev_*` cũ, giữ mục cũ tới TM11 (có test) |
| Mục ini `[tsudev_account]` (installation_id, nhắc gia hạn, cách đăng nhập) | `tsudev_account` | như nhau | **CHƯA đổi** - TM5 dự kiến đổi |
| Tệp đệm `tsudev_entitlement.jws`, `tsudev_jwks.json` | như nhau | như nhau | **CHƯA đổi** - TM5 dự kiến đổi |
| Credential Manager `tsudev/tsutramon/refresh_token` | như nhau | như nhau | **CHƯA đổi** - TM5 dự kiến đổi |

Kết luận: không có thay đổi nào từ bản 0101 tới `main` làm đổi nơi lưu (`git log v26.12.0101..main -- tsutramon/` trống). 4 định
danh `tsudev_*` còn lại thuộc TM5: đã ghi ràng buộc DL1 vào `docs/PLAN.md` mục TM5 - PR riêng (không gộp đổi chữ thương hiệu), đọc
tên cũ khi tên mới trống (refresh token thì chép sang đích mới, không xoá đích cũ tới TM11) và test nâng cấp từ 0101. Dữ liệu D1
(không >= D2) nên không cần phiếu rà soát bảo mật riêng.
