# Phiếu MH1 - Mã hoá dữ liệu bí mật lúc lưu trữ (tsutramon)

- **Từ**: phiên điều phối tsumind-standards, 01/12/2026 (chủ dự án ủy quyền phát phiếu)
- **Phiếu gốc**: `~/projects/tsudev-standards/tsudev-standards/logs/handover/20261201-MH1_ma-hoa-du-lieu-bi-mat-luc-luu-tru-toan-he.md` (nhóm A-D, quy trình 6 bước, điều cấm). Mẫu đã làm: tsufiles PR #165 / XK1.
- **Nhóm áp dụng**: A, C (xác nhận)

## 1. Tài sản phát hiện (khảo sát CHỈ siêu dữ liệu 01/12/2026)

- A: khoá ECDSA chỉ nằm trong GitHub secret, repo chỉ có khoá công khai - xác nhận không còn bản rõ ở nơi khác trên máy/E:.
- C: `~/backups/github/20261109/*.bundle` - không bí mật, chỉ xác nhận.

## 2. Việc cần làm

1. Kiểm kê lại bằng `python3 ~/.claude/hooks/noleak-inspect.py <tệp>` (bản đã sửa #135) - KHÔNG đọc nội dung tệp bí mật.
2. Khoá ký phát hành (nhóm A): mã hoá lại bằng `age` với CÙNG khoá - **KHÔNG BAO GIỜ xoay khoá ký/updater**. Ký thử một tệp mẫu
   và kiểm chữ ký bằng khoá công khai TRƯỚC khi `shred -u` bản rõ. Mật khẩu không nằm cùng thư mục với khoá.
3. Tệp `.env`/token (nhóm B): đúng `KEY=VALUE`, quyền 600, thư mục 700, chỉ trên ổ Linux.
4. Sao lưu (nhóm C): chỉ `.age`; bản rõ đã có `.age` tương ứng (kiểm giải mã được) thì `shred -u`.
5. Dữ liệu người dùng (nhóm D): quyền 600, không bản rõ ngoài máy.
6. Cần `age`/`minisign`: máy chưa cài - chủ dự án chạy `sudo apt install age minisign` (đã ghi STATE điều phối).

## 3. Tiêu chí xong

- Không còn khoá/bí mật bản rõ ngoài chuẩn 12.2; mọi tệp RAW_TOKEN đã KEY=VALUE; ký thử đạt; ghi kết quả + ngày giờ vào mục 4.
- Phát hiện nguy cơ lộ mới: phiếu XK theo `.standards/docs/templates/XOAY_KHOA.md`, báo chủ dự án.

## 4. Kết quả (agent repo điền)

- 01/12/2026 18:25 (agent tsutramon-d7) - **XONG, không phát hiện nguy cơ mới, không cần phiếu XK.**
- **A (khoá ký ECDSA P-256 của `version_signed.xml`)**: chỉ nằm trong secret `UPDATE_SIGNING_KEY` (environment `release`);
  repo chỉ có khoá công khai `tools/keys/update_signing_pub.pem`. Kiểm: tìm mọi tệp `*.pem|*.key|*.der|*.p8` < 20 KB trong `~`
  và `/mnt/e` (bỏ `node_modules`, `.git`, `.cargo`, `~/.claude/sessions`) - 49 tệp; với mỗi tệp chỉ lấy khoá CÔNG KHAI suy ra
  (`openssl pkey -pubout`, so băm DER, không in gì của khoá bí mật) và so với khoá công khai của repo: **0 tệp trùng**.
  Không có tệp nào mang tên `*tramon*`/`*trafficmonitor*` dạng khoá/`.env`/`.age` ngoài `~/.config/tsumind/tsutramon-cloudflare.env`.
  Không cần mã hoá lại bằng `age` (không có bản rõ), không xoay khoá.
- **B (token)**: `~/.config/tsumind/tsutramon-cloudflare.env` - `noleak-inspect`: `KEY=VALUE` (`CLOUDFLARE_API_TOKEN`),
  quyền 600, thư mục `~/.config/tsumind` 700, ổ Linux. ĐẠT.
- **C (`~/backups/github/20261109/`)**: thư mục 700, tệp 600, ổ Linux. `gitleaks git TrafficMonitor-VN.git` (2423 commit),
  `gitleaks dir` cho `TrafficMonitor-VN-releases/` và `TrafficMonitor-VN-issues-prs.json`: **no leaks found** ⇒ không chứa bí mật,
  không cần `.age`. (`.bundle` là bản đóng gói cùng repo đã quét ở dạng `.git`.)
- **D**: repo không giữ dữ liệu người dùng trên máy phát triển (dữ liệu D1 nằm trên máy người dùng).
