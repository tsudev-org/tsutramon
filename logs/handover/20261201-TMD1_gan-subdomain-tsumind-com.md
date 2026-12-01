# PHIẾU BÀN GIAO 20261201-TMD1 - Gắn tên miền `*.tsumind.com` cho repo `tsutramon`

- **Từ:** phiên `tsuswico` (01/12/2026, theo yêu cầu trực tiếp của chủ dự án)
- **Tới:** phiên agent của repo `tsutramon`
- **Trạng thái:** XONG 01/12/2026
- **Phiếu chủ (điều phối):** `~/projects/tsudev-standards/tsudev-standards/logs/handover/20261201-TMD1_hoan-thien-ten-mien-tsumind-com-va-subdomain-toan-he.md` - phiên `tsudev-standards` theo dõi, gắn chuyển hướng 301 và Access.
- **Liên quan:** phiếu `20261130-TM7_doi-ten-tsudev-tsumind.md` của repo này (mục B9), `.standards/docs/TSUMIND_MIGRATION.md`
  mục 3.1 + 4 (Giai đoạn A8: P1-T39, P1-T40) + 5 (Phase 5, 9).

## 0. Vì sao

Chủ dự án yêu cầu (01/12/2026) mỗi dự án **hoàn thiện tên miền `<nhãn>.tsumind.com`** của mình (D-15: cùng nhãn subdomain,
`*.tsudev.com` chỉ còn 301). Zone `tsumind.com` đã active (NS Cloudflare, Email Routing, TLS Full strict, WAF) nhưng **chưa có bản
ghi web nào** - không ai gắn thì mục B9 của phiếu TM7 kẹt mãi ở điều kiện "host mới trả 200".

## 1. Tên miền của repo này (kiểm kê API + DoH 01/12/2026)

| Host cũ | Host mới | Loại tài nguyên | Cấu hình |
| --- | --- | --- | --- |
| `tramon.tsudev.com` | `tramon.tsumind.com` | Pages custom domain `tsudev-trafficmonitor` | dự án Pages của `website/` |

Lưu ý riêng:

- App có danh sách host tin cậy `FORK_TRUSTED_HOSTS` (`ForkConfig.h`) chứa `tramon.tsudev.com`: thêm `tramon.tsumind.com` vào app TRƯỚC khi app nào trỏ sang host mới; giữ host cũ tới TM11.
- Updater bản đã cài gọi GitHub (`version_signed.xml`) + raw - không qua host này, nhưng vẫn ghi rõ ở mục Kết quả.
- Host cũ `trafficmonitor.tsudev.com` cũng trỏ Pages `tsudev-trafficmonitor`: KHÔNG tạo `trafficmonitor.tsumind.com`; ghi ở mục 5 nếu bản cũ còn gọi host này (để miễn trừ 301).

## 2. Việc cần làm

> **Chế độ 6b (phiếu chủ):** phiên điều phối có thể đã gắn hộ domain bằng API. Kiểm trước: `curl -sI https://<host>.tsumind.com`.
> Nếu đã gắn: bỏ bước gắn, nhưng **BẮT BUỘC** thêm dòng custom domain mới vào wrangler/cấu hình Pages của repo TRƯỚC lần deploy kế
> (deploy từ cấu hình cũ có thể gỡ domain vừa gắn), rồi làm tiếp các bước còn lại.

- [x] **Gắn song song** tên miền mới cạnh tên cũ (KHÔNG xoá tên cũ):
  - Worker: thêm `{ "pattern": "<host>.tsumind.com", "custom_domain": true }` vào `routes` cạnh dòng cũ trong wrangler (wrangler tự tạo
    DNS + chứng chỉ; zone `tsumind.com` cùng tài khoản Cloudflare - đã đo).
  - Pages: thêm custom domain `<host>.tsumind.com` vào dự án Pages (API `pages/projects/<tên>/domains` hoặc dashboard); ghi tên dự án
    Pages + cách gắn vào tài liệu triển khai của repo để lần sau không phải dò.
  - R2: *Bucket → Settings → Custom Domains*.
- [x] **Deploy bằng token của dự án** (`~/.config/tsumind/<repo>-cloudflare.env`, `KEY=VALUE`, 600) qua script deploy có bước kiểm chỉ-đọc.
  KHÔNG `wrangler login`/`logout`, không dùng phiên OAuth chung. Chưa có token/thiếu quyền ⇒ ghi việc 👤 vào `logs/STATE.md` với đúng
  quyền cần (`Workers Scripts:Edit` + `Workers Routes:Edit` trên zone `tsumind.com`, hoặc `Cloudflare Pages:Edit`) rồi làm phần mã trước.
- [x] **Kiểm (P1-T40):** `curl -sI https://<host>.tsumind.com` trả **cùng mã** với host cũ, chứng chỉ khớp tên, có header bảo mật
  (HSTS do zone quyết - không tự thêm `preload`); nội dung trang giống host cũ.
- [x] **Ứng dụng nhận cả hai tên** (giữ tên cũ tới TM11, gắn `TMNC-EXCEPTION`): CSP, CORS, OAuth redirect, danh sách host tin cậy,
  origin WebSocket/WebAuthn nếu có.
- [x] **Bật B9** (phiếu TM7 của repo): canonical, `og:url`, `sitemap.xml`, `robots.txt`, link trong app/README/manifest đổi sang host mới
  qua MỘT chỗ cấu hình. Tên cũ vẫn phục vụ được.
- [x] **Danh sách miễn trừ 301**: liệt kê mọi tiền tố đường mà bản app ĐÃ CÀI còn gọi vào host cũ (updater, API, tải tệp, kho gói).
  Phiên điều phối dùng danh sách này khi bật 301 `tsudev.com` → `tsumind.com` (TM10). Không có thì ghi "không có".
- [x] Điền mục 5, nhắn phiên `tsudev-standards` (ListAgents → SendMessage; không có phiên thì để phiếu, phiên điều phối đo định kỳ).

## 3. KHÔNG được làm

- Không gỡ custom domain/route `*.tsudev.com`, không tự đặt 301 trên `tsudev.com` (phiên điều phối làm ở TM10 qua `tsumind-infra`).
- Không sửa bản ghi DNS/rule zone `tsumind.com` bằng tay hay từ repo này (IaC ở `tsumind-infra`); cần rule zone ⇒ nhắn phiên điều phối.
- Không gắn host nằm sau Cloudflare Access trước khi phiên điều phối xác nhận hostname mới đã vào ứng dụng Access.
- Không in/ghi giá trị token; không tạo/xoay token nền tảng. Không đổi tên repo/org; tên `tsudev*` cũ vẫn bất khả xâm phạm.

## 4. Tiêu chí nghiệm thu

- [x] Mọi host mục 1: `curl -sI https://<host>.tsumind.com` = mã như host cũ, chứng chỉ hợp lệ - dán bảng đo vào mục 5.
- [x] Host cũ `*.tsudev.com` vẫn chạy như trước.
- [x] Build/test/cổng kiểm của repo xanh; `check-naming.sh` không báo tên mới sai.
- [x] Mục B9 phiếu TM7 đánh dấu xong (hoặc ghi lý do chờ); danh sách miễn trừ 301 đã gửi.

## 5. Kết quả xử lý (agent repo `tsutramon` điền)

- 01/12/2026: domain đã được phiên điều phối gắn (6b). Cấu hình repo: `scripts/deploy-website.sh` ghim account + dự án Pages
  `tsudev-trafficmonitor` + kiểm CẢ HAI tên miền đã gắn trước khi deploy (`--kiem` chỉ-đọc). Pages gắn domain ở dự án (không ở
  wrangler.toml) nên deploy không gỡ được domain. Token dự án `~/.config/tsumind/tsutramon-cloudflare.env` CHƯA có ⇒ script dùng
  thư mục wrangler riêng của dự án; 👤 chủ dự án tạo token (quyền `Account > Cloudflare Pages: Edit`) - ghi ở STATE.
- B9 bật (PR #114): canonical/og/sitemap/robots/security.txt → `tramon.tsumind.com`; app nhận cả hai host (`FORK_TRUSTED_HOSTS`).
- Deploy `8c956dc` (12:27 01/12/2026). Đo:

  | Host | Mã `/` | Chứng chỉ (CN, hết hạn) | HSTS | CSP | nosniff | Referrer | canonical |
  | --- | --- | --- | --- | --- | --- | --- | --- |
  | `tramon.tsumind.com` | 200 | `tramon.tsumind.com`, 01/03/2027 | có | có | có | có | `https://tramon.tsumind.com/` |
  | `tramon.tsudev.com` | 200 | `tramon.tsudev.com`, 22/02/2027 | có | có | có | có | `https://tramon.tsumind.com/` |

  `/brand/logo-tsudev-trafficmonitor.png` 301 (giữ), `/.well-known/security.txt` 200.
- **Danh sách miễn trừ 301: không có.** Updater mọi bản đã cài gọi GitHub (`github.com/.../releases/latest/download/version_signed.xml`,
  link tải Releases) và `raw.githubusercontent.com/.../version_utf8.info` - không gọi host `*.tsudev.com`. App chỉ mở trình duyệt tới
  `tramon.tsudev.com` (trang chủ/hướng dẫn) - 301 sang `tramon.tsumind.com` cùng đường dẫn là đúng. Riêng `tsudev.com/oidc/*`,
  `tsudev.com/api/*` (đăng nhập, quyền lợi Pro - bản 26.11.2502 đã cài gọi trực tiếp bằng WinHTTP, POST): KHÔNG được 301
  (POST + PKCE không theo chuyển hướng) cho tới khi máy chủ OIDC chuyển (TM5) - thuộc phiếu của repo `tsumind`.

- 301 `tramon.tsudev.com` → `tramon.tsumind.com` (tsumind-infra#15, phiên điều phối) đo lại 01/12/2026: `/`, `/huong-dan/?a=1` → 301
  giữ đường + query; `/.well-known/security.txt` 200; `trafficmonitor.tsudev.com/tai-ve/` → 301 `tramon.tsumind.com/tai-ve/`. ĐẠT.

## Ghi chú phiên điều phối (01/12/2026, TMD1)

- ĐÃ GẮN HỘ (6b): `tramon.tsumind.com` → Pages `tsudev-trafficmonitor` (CNAME proxied), ĐẠT P1-T40 (200). B9 làm được ngay. `trafficmonitor.tsudev.com` KHÔNG có tên mới - chỉ 301 về `tramon.tsumind.com` ở TM10.
- Gửi phiên điều phối danh sách đường KHÔNG được 301 (updater `version_signed.xml`/`version_utf8.info`... nếu gọi qua host này).
Kiểm: `~/projects/tsumind-infra/scripts/check-hosts.sh <nhãn>` (mã giống host cũ, chứng chỉ, 4 header).
