**Tiếng Việt | [English](./SkinGallery_en-us.md)** · [Trang chủ](./README.md) · [Hỏi đáp](./Help.md) · [Tự làm skin](./HuongDanTaoSkin.md)

# Kho giao diện (skin) - TsuTramon

Trang này được mở từ liên kết **Tải thêm mẫu mạng** trong hộp thoại **Kho Giao diện (Skin)**.

## Skin có sẵn trong bản phát hành

Mọi bản phát hành của TsuTramon kèm sẵn các skin dưới đây trong thư mục `skins` cạnh `TsuTramon.exe`. Ảnh dưới đây là ảnh nền chế độ hiện thêm thông số (`background_l`); chữ và số do chương trình vẽ lên khi chạy.

| Tên thư mục | Ảnh nền | Ghi chú |
|---|---|---|
| `0_tsumind_Cu` | ![](./Screenshots/skins/0_tsumind_Cu.png) | **Skin mặc định** - chú cú TsuMIND, nền sáng |
| `tsumind_Logo` | ![](./Screenshots/skins/tsumind_Logo.png) | Logo TsuTramon, nền đen |
| `tsumind_VongMang` | ![](./Screenshots/skins/tsumind_VongMang.png) | Biểu tượng TsuMIND, nền tối |
| `tsumind_DoThi_Sang` | ![](./Screenshots/skins/tsumind_DoThi_Sang.png) | Đồ thị mạng, nền sáng; hiện thêm GPU và ổ cứng (`skin.xml`) |
| `tsumind_DoThi_Toi` | ![](./Screenshots/skins/tsumind_DoThi_Toi.png) | Đồ thị mạng, nền tối; hiện thêm GPU và ổ cứng (`skin.xml`) |
| `GiaoDien03` | ![](./Screenshots/skins/GiaoDien03.png) | Nền tối |
| `GiaoDien05` | ![](./Screenshots/skins/GiaoDien05.png) | |
| `GiaoDien06` | ![](./Screenshots/skins/GiaoDien06.png) | Nền tối |
| `GiaoDien08` | ![](./Screenshots/skins/GiaoDien08.png) | Nền tối |
| `GiaoDien09` | ![](./Screenshots/skins/GiaoDien09.png) | |
| `GiaoDien10` | ![](./Screenshots/skins/GiaoDien10.png) | Dạng biểu tượng, gọn |
| `GiaoDien10_Doc` | ![](./Screenshots/skins/GiaoDien10_Doc.png) | Dạng dọc |
| `GiaoDien11` | ![](./Screenshots/skins/GiaoDien11.png) | Ô màu CPU/RAM |

Các skin `0_tsumind_Cu`, `tsumind_Logo`, `tsumind_VongMang`, `tsumind_DoThi_Sang`, `tsumind_DoThi_Toi` do TsuMIND thiết kế (nguồn ảnh và script sinh ở `tools/skin_assets/`: `make_skins.py`, `make_skins_dothi.py`). Các skin `GiaoDien*` kế thừa từ dự án gốc TrafficMonitor (xem [NOTICE.md](./NOTICE.md)). Từ V1.90-vn, bốn skin có hình nhân vật hoạt hình của bên thứ ba (`0_MacDinh`, `MacDinh2`, `GiaoDien01`, `GiaoDien02`) không còn kèm theo; máy đang dùng các skin này sẽ tự chuyển sang `0_tsumind_Cu`.

## Cài thêm skin

1. Mỗi skin là **một thư mục** gồm `skin.xml` hoặc `skin.ini` và ảnh nền `background.bmp`/`background.png` (cửa sổ thường) và `background_l.bmp`/`background_l.png` (khi hiện thêm thông số).
2. Chép cả thư mục skin vào thư mục `skins` cạnh `TsuTramon.exe`.
3. Mở menu chuột phải → **Chức năng khác** → **Đổi giao diện...**, chọn skin vừa chép rồi bấm **OK**.

> ⚠️ Skin chỉ chứa ảnh và tệp cấu hình văn bản, không chứa mã chạy được. Dù vậy, chỉ tải skin từ nguồn bạn tin cậy và không chạy tệp `.exe`/`.bat` đi kèm gói skin.

## Tự làm skin

Xem [Hướng dẫn tạo skin](./HuongDanTaoSkin.md): bố cục, toạ độ từng mục, màu chữ, ảnh nền PNG trong suốt và cách thử nghiệm.

## Đóng góp skin

Bạn có skin muốn chia sẻ? Mở [Issue](https://github.com/tsumind-org/tsutramon/issues) hoặc Pull Request thêm thư mục skin vào `tsutramon/skins` kèm:

* ảnh nền do bạn tự thiết kế hoặc có quyền phân phối lại (không dùng logo, nhân vật, hình ảnh có bản quyền của bên thứ ba);
* tên tác giả trong `skin_author` của tệp cấu hình;
* đồng ý phát hành theo giấy phép của dự án ([LICENSE](./LICENSE)).
