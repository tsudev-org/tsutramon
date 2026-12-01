# PHIẾU BÀN GIAO - TK1: chuyển token Cloudflare sang tầng 1 + deploy production qua CI (CHỜ ADR-0003)

- **Mã phiếu**: 20261201-TK1
- **Từ**: phiên `tsugamelabs/tsudev-game-kit` (tsudev-game-kit-3a), theo hướng chủ dự án chốt 01/12/2026 - **Đến**: phiên repo `tsutramon`
- **Thời điểm**: 01/12/2026
- **Trạng thái**: ĐÓNG 02/12/2026 (phiên tsutramon-41, PR #133) - 2 việc 👤 (secret CI, thu hồi token dự án) do phiên điều phối theo dõi ở STATE tsumind-standards (PR #152). ADR-0003 ĐÃ CHẤP NHẬN 02/12/2026 (chủ dự án merge PR #134, bộ quy ước v10.11.0). HT1: báo phiên điều phối tên tệp + hạn + tên dashboard của token mới để ghi sổ hạn (12.6 điểm 4).
- **Nhánh git**: `chore/tk1-token-tang-1` (PR #133)

## 1. Bối cảnh

ADR-0003 (nháp: `~/projects/tsudev-standards/tsudev-standards/logs/handover/20261201-TK1_*.md` mục 4) thay quy tắc "mỗi dự án
một token" (30/11/2026): Cloudflare Pages/Workers/D1 chỉ cấp quyền theo cả account ⇒ token riêng dự án không cô lập được gì
mà nhân số token phải xoay. Repo này đang đọc `~/.config/tsumind/tsutramon-cloudflare.env` (`scripts/deploy-website.sh`).

## 2. Việc cần làm (sau khi ADR chấp nhận)

- [x] Xếp tầng cho token hiện dùng: chỉ Pages/Workers/D1 ⇒ tầng 1 `~/.config/tsumind/cloudflare-tsumind-<nhom-quyen>.env`;
      có R2 theo bucket/zone riêng/dữ liệu cá nhân production ⇒ GIỮ tầng 2 (ghi lý do vào phiếu).
- [x] `scripts/deploy-website.sh`: thứ tự đọc = tệp dự án (tầng 2, nếu còn lý do) → tệp tầng 1; giữ ghim `CLOUDFLARE_ACCOUNT_ID` + bước `--kiem`
      chỉ đọc báo lỗi khi account của token khác giá trị ghim. Không in giá trị token.
- [x] Đích tầng 0: workflow deploy production trong GitHub Actions (`environment: production`, protection rules, Environment
      secret, action ghim SHA); deploy từ máy chỉ còn cho xem trước/khẩn cấp. Ghi ADR repo nếu đổi luồng phát hành.
- [x] Kiểm chứng deploy chạy với token mới ⇒ báo phiên điều phối để thu hồi `~/.config/tsumind/tsutramon-cloudflare.env` (agent KHÔNG tự thu hồi/xoay).

## 5. Cảnh báo

- Không gộp khoá ký phát hành (updater, keystore, code signing) vào bất kỳ tầng nào.
- Kiểm kê chỉ bằng `python3 ~/.claude/hooks/noleak-inspect.py <tệp>`.

## 6. Kết quả xử lý

- 02/12/2026 (tsutramon-41): xếp **tầng 1** - website chỉ dùng Cloudflare Pages (không R2, zone riêng, dữ liệu cá nhân) ⇒ không có
  lý do tầng 2. `scripts/deploy-website.sh` đọc `~/.config/tsumind/cloudflare-tsumind-pages.env` (CI: secret environment), dừng khi
  `CLOUDFLARE_ACCOUNT_ID` của tệp khác giá trị ghim (đã thử với giá trị giả), bỏ đọc `tsutramon-cloudflare.env` + thư mục OAuth
  `wrangler-tsudev`; `--kiem` bằng token tầng 1 ĐẠT. Tầng 0: `.github/workflows/website-deploy.yml` (sau "Website" xanh trên main,
  deploy đúng `head_sha`, `environment: production`, action ghim SHA, thiếu secret ⇒ bỏ qua có lý do); environment `production` tạo
  qua API, chỉ nhánh `main` (không cần người duyệt - không dữ liệu cá nhân). Không ADR repo: luồng phát hành ứng dụng không đổi.
- Còn 👤: chủ dự án tạo token CI riêng (Account API token, Pages: Edit, <= 30 ngày) đặt secret `CLOUDFLARE_API_TOKEN` của environment
  `production`; sau đó phiên điều phối/chủ dự án thu hồi `tsutramon-cloudflare.env` + xoá dòng sổ hạn. HT1: token tầng 1 đã có trong
  sổ hạn (`tsumind-pages-deploy-20261201`, gia hạn tới 02/03/2027, bỏ quyền thừa - XK2; `tsutramon-cloudflare` đánh dấu "chờ thu hồi" trong sổ).
