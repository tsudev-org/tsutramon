#!/usr/bin/env bash
# deploy-website.sh - đưa website/ (tramon.tsumind.com) lên Cloudflare Pages bằng thông tin tài khoản RIÊNG của dự án.
#
#   scripts/deploy-website.sh --kiem   chỉ đọc: đúng tài khoản, dự án Pages tồn tại, có đủ tên miền; không ghi gì
#   scripts/deploy-website.sh          kiểm như trên, build (npm run build) rồi deploy nhánh main
#
# Thông tin tài khoản (quy tắc "Token triển khai theo DỰ ÁN", ~/.claude/CLAUDE.md, 30/11/2026), theo thứ tự:
#   1. ~/.config/tsumind/tsutramon-cloudflare.env (KEY=VALUE, quyền 600): CLOUDFLARE_API_TOKEN với quyền
#      "Account > Cloudflare Pages: Edit" trên đúng tài khoản dưới đây. Chủ dự án tạo; agent không tự tạo/xoay.
#   2. Thư mục cấu hình wrangler riêng của dự án ~/.config/wrangler-tsudev (TMNC-EXCEPTION; đăng nhập OAuth tách khỏi phiên wrangler
#      chung của máy - phiên chung có thể đang ở tài khoản khác). TMNC-EXCEPTION: tên thư mục cục bộ có sẵn.
# KHÔNG `wrangler login/logout` trên phiên chung. Không in giá trị token.
set -euo pipefail

ACCOUNT_ID=9541f44e84433a32b013ec31bae14848     # ghim: sai tài khoản thì wrangler báo lỗi thay vì ghi nhầm
PROJECT=tsudev-trafficmonitor                   # TMNC-EXCEPTION: tên dự án Pages giữ nguyên (hạ tầng đang chạy, D-07)
DOMAINS=(tramon.tsumind.com tramon.tsudev.com)  # TMNC-EXCEPTION: tên miền cũ giữ song song tới TM11

cd "$(git rev-parse --show-toplevel)/website"
TOKEN_FILE="$HOME/.config/tsumind/tsutramon-cloudflare.env"
if [[ -f "$TOKEN_FILE" ]]; then
  set -a; . "$TOKEN_FILE"; set +a
  echo "Tài khoản: token dự án ($TOKEN_FILE)"
elif [[ -d "$HOME/.config/wrangler-tsudev" ]]; then   # TMNC-EXCEPTION
  export XDG_CONFIG_HOME="$HOME/.config/wrangler-tsudev"   # TMNC-EXCEPTION: thư mục cục bộ có sẵn
  echo "Tài khoản: cấu hình wrangler riêng của dự án (chưa có $TOKEN_FILE)"
else
  echo "Thiếu thông tin tài khoản: tạo $TOKEN_FILE (CLOUDFLARE_API_TOKEN, quyền Cloudflare Pages: Edit)." >&2
  exit 1
fi
export CLOUDFLARE_ACCOUNT_ID="$ACCOUNT_ID"

# Kiểm chỉ-đọc: liệt kê dự án Pages của đúng tài khoản; phải thấy dự án và mọi tên miền.
list=$(npx wrangler pages project list 2>&1) || { echo "$list" | tail -5 >&2; echo "Không đọc được dự án Pages (sai tài khoản/hết quyền?)." >&2; exit 1; }
row=$(grep -E "(^|[│ ])$PROJECT([│ ]|$)" <<<"$list" || true)
[[ -n "$row" ]] || { echo "Không thấy dự án Pages $PROJECT trong tài khoản $ACCOUNT_ID." >&2; exit 1; }
for d in "${DOMAINS[@]}"; do
  grep -q -- "$d" <<<"$row" || { echo "Dự án $PROJECT chưa gắn tên miền $d - gắn trước khi deploy (phiếu TMD1)." >&2; exit 1; }
done
echo "KIỂM ĐẠT: dự án $PROJECT, tên miền: ${DOMAINS[*]}"
[[ "${1:-}" == "--kiem" ]] && exit 0

npm run build
npx wrangler pages deploy dist --project-name "$PROJECT" --branch main --commit-dirty=true
