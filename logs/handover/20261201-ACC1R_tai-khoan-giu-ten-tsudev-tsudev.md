# PHIẾU BÀN GIAO - D-19: tài khoản giữ tên `tsudev-tsudev`, gỡ phụ thuộc tên người trên GitHub

- **Mã phiếu**: 20261201-ACC1R
- **Từ**: phiên điều phối `tsumind-standards` (projects-40) - **Đến**: phiên repo `tsutramon`
- **Thời điểm**: 01/12/2026
- **Trạng thái**: XONG phần làm được 01/12/2026 (manifest tiền tố mới: lúc phát hành bản kế)
- **Nguồn**: bộ quy ước `v10.8.0` - `TSUMIND_MIGRATION.md` mục 0.6.2 (D-19), `GIT_WORKFLOW.md` mục 7; phiếu gốc ACC1 ở repo standards

## 1. Bối cảnh (đo 30/11-01/12/2026)

- Tài khoản làm việc của chủ dự án (id `291851597`) nay tên **`tsumind-tsudev`**. Tên **`tsudev-tsudev`** nay là **tài khoản giữ tên**
  khác (id `245447864`, trước là `b4djl1h`): `@tsudev-tsudev` / `github.com/tsudev-tsudev` KHÔNG còn là chủ dự án.
- Chuyển hướng `github.com/tsudev-tsudev/<repo cũ>` vẫn 301 - chỉ chết nếu có repo CÙNG TÊN dưới `tsudev-tsudev`.
  `MUST NOT` tạo/fork/đổi tên repo nào thành tên cũ ở đó.
- Nhãn `gh` trên máy lệch: `gh auth token --user tsudev-tsudev` = tài khoản `tsumind-tsudev`. Kiểm tên thật bằng `gh api user -q .login`.
- Nguyên tắc mới: `CODEOWNERS`, ruleset bypass, URL updater/manifest/tài liệu tải về chỉ dùng team/org
  (`@tsumind-org/chu-so-huu`, `github.com/tsumind-org/<repo>`), không tên người. Cổng `check-standards.sh` mục 5c cảnh báo
  (cần `sync-standards.sh --ref v10.8.0` sau khi bản này phát hành).
- Đo lại: `~/projects/tsudev-standards/tsudev-standards/scripts/b11/gh-url-audit.sh --owner tsudev-tsudev --chi-tiet`.

## 2. Việc của repo này
- [ ] `tsutramon/ForkConfig.h` (3 dòng) + `tests/UpdateSecurityTests.cpp` (7), `tests/UpdateDownloadTests.cpp`, `tests/fixtures/version_signed.xml`:
      tiền tố tin cậy/link tải còn `tsudev-tsudev/tsudev-trafficmonitor/...`. Bản kế tiếp: manifest ký trỏ `tsumind-org/tsutramon`,
      updater chấp nhận tiền tố mới; giữ tiền tố cũ CHỈ khi manifest đang phát hành còn ghi nó (xem `TSUMIND_MIGRATION.md` 0.6.1 điểm 6), thêm test âm.
- [ ] `version_utf8.info` (6 dòng), `.github/workflows/release.yml`, README/README_en-us/SECURITY.md, `tools/check_urls.py`, UpdateLog: đổi sang
      URL org (`github.com/tsumind-org/tsutramon`); bản cũ đã cài đọc `version_utf8.info` raw - kiểm đường raw cũ vẫn chuyển hướng trước khi đổi nội dung.
- [x] `CODEOWNERS` đã dùng team org (PR #113 đã merge) - không cần làm.

## 3. Ràng buộc

- Lịch sử (nhật ký phiên, ADR, CHANGELOG, `.handoff/` cũ) GIỮ NGUYÊN - không viết lại quá khứ.
- `CODEOWNERS`, `NOTICE`, `LICENSE`, dòng bản quyền bị cổng "Bảo vệ bản quyền" chặn ⇒ PR riêng, chờ chủ dự án duyệt; KHÔNG Approve
  bằng tài khoản `nguyentrangtinhsu`, không lách cổng.
- Updater: đổi tiền tố tin cậy chỉ khi manifest ký mới đã phát hành ở URL mới; giữ test âm. KHÔNG xoay khoá ký.
- Không in token; `GH_TOKEN=$(gh auth token --user tsudev-tsudev) <lệnh>` (nhãn này = tài khoản `tsumind-tsudev`).
- Xong: cập nhật STATE của repo, đánh dấu phiếu XONG, nhắn phiên điều phối `projects-40` (hoặc ghi STATE để phiên sau đọc).

## 4. Kết quả (phiên repo `tsutramon` điền, 01/12/2026)

- Updater đã chấp nhận tiền tố `tsumind-org/tsutramon` (B11 #112, có test âm tên cũ). Manifest ký VẪN ghi link tải
  `tsudev-tsudev/tsudev-trafficmonitor/...` (TMNC-EXCEPTION) vì bản đã cài <= 26.11.1202 chỉ tin tiền tố đó - đúng 0.6.1 điểm 6;
  đổi sang tiền tố mới khi các bản đó hết được hỗ trợ (ghi ở `docs/PLAN.md` TM7b/TM11). Raw cũ `version_utf8.info` vẫn chuyển hướng
  (đo 4 đường ở P7); nội dung tệp giữ nguyên văn cho bản cũ.
- README/SECURITY/release.yml/check_urls: đã ở URL org (#112, #114). Lịch sử không viết lại. Không xoay khoá.
