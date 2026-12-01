# PHIẾU BQ1 - Trang "Bản quyền": tác giả, đồng tác giả, contributors, các phiên bản

- **Mã phiếu**: 20261125-BQ1 - **Từ**: phiên `tsudev-7d` (repo tsudev), 25/11/2026 - **Trạng thái**: ĐÓNG (01/12/2026)
- **Phiếu gốc**: `~/projects/tsudev/logs/handover/20261125-ECO1_nhan-open-private-ho-so-ung-ho-go-pro.md` (mục 1.2, 5)
- **Yêu cầu chủ dự án (25/11/2026)**: minh bạch quyền tác giả - người dùng phân biệt được sản phẩm do cá nhân/cộng đồng
  xây; đáp ứng điều khoản giấy phép và pháp luật về quyền tác giả.

## Việc

1. **trang Bản quyền của Tsu Tramon** hiện ĐẦY ĐỦ:
   - Tác giả: TsuDEV (Nguyễn Trang Tình Sử) - repo `tsudev-org/tsutramon`.
   - Đồng tác giả: repo gốc TrafficMonitor (zhongyang219/TrafficMonitor) - tác giả gốc là ĐỒNG TÁC GIẢ.
   - Contributors: danh sách tài khoản GitHub có đóng góp ở repo gốc VÀ repo `tsudev-org/tsutramon` (ảnh đại diện, tên, liên kết hồ
     sơ, số commit), lọc bot (`[bot]`, dependabot, github-actions).
   - Các phiên bản: danh sách Release (tag, ngày DD/MM/YYYY, liên kết ghi chú phát hành), đánh dấu bản mới nhất.
2. **Nguồn số liệu (0 đồng, không gọi GitHub lúc người dùng mở trang)**: script gọi GitHub REST
   `GET /repos/{owner}/{repo}/contributors` + `/releases` (trong CI dùng `GITHUB_TOKEN`), ghi JSON vào repo; Action
   hằng tuần mở PR khi đổi (ghim SHA action, quyền tối thiểu). Không có web thì nhúng vào màn hình "Giới thiệu/Bản
   quyền" của app.
3. Giữ nguyên NOTICE/LICENSE và ghi công tác giả gốc theo giấy phép; trang chỉ BỔ SUNG, không thay NOTICE.
4. Định dạng dòng ngắn dùng chung toàn hệ (tsudev.com hiện trên thẻ app): `Author: TsuDEV + N Contributors` - N là số
   contributor KHÁC chủ dự án (đếm cả repo gốc).
5. Giao diện theo `.standards` (Sáng · Tối · Hệ thống, tương phản AA), không ghi "do AI".

## Kết quả xử lý

- 25/11/2026 - tsudev-7d: mở phiếu.
- 25/11/2026 - tsudev-trafficmonitor-62: nhận phiếu. Chủ dự án chốt làm ĐÚNG như phiếu (thay quyết định 09/11/2026 chỉ giữ tên tác giả gốc trong LICENSE*/NOTICE); xếp hàng đợi phiên kế tiếp (phiếu bàn giao 20261125-05 mục 2.2).
- 01/12/2026 - agent-tsutramon: XONG, PR #119. Mục 1: `/ban-quyen/` có Tác giả TsuMIND, Đồng tác giả zhongyang219, contributors 2 repo (ảnh, tên, hồ sơ, số commit, lọc bot + tài khoản tự động ImgBotApp/claude/weblate + tài khoản chủ dự án), 15 phiên bản (DD/MM/YYYY, Mới nhất). Mục 2: `website/scripts/ban-quyen-github.mjs` ghi JSON + ảnh tự host, workflow `ban-quyen.yml` hằng tuần (ghim SHA, quyền theo job). Mục 3: NOTICE/LICENSE không đổi. Mục 4: `Author: TsuMIND + 53 Contributors` (52 repo gốc + tác giả gốc; tsutramon 0). Mục 5: axe Sáng/Tối 0 lỗi, không chữ "do AI". App: hộp Giới thiệu giữ nút Giấy phép (đã có website, không nhúng thêm).
- Lệch cần báo `tsumind`: `packages/ui/src/lib/contributors.json` ghi `tsumind-org/tsutramon: 0` (chỉ đếm repo tsutramon) - theo mục 4 phiếu phải là 53 (đếm cả repo gốc). Nguồn số: `website/src/data/ban-quyen.json` trường `soContributors`.
- 01/12/2026 - agent-tsutramon: merge #119 (`405f9b6`), deploy production + đo ĐẠT. Phiếu BQ1C gửi `tsumind` (~/projects/tsudev/logs/handover/20261201-BQ1C_*.md).
