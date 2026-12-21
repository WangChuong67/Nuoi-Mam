# Firmware Mầm V3.1

[Trang dự án](../README.md) · [Nạp trên web](https://nuoi-mam.laceygoby65.chatgpt.site) · [Hướng dẫn sử dụng](../docs/SU_DUNG.md)

**Đích biên dịch** là LCDWiki ES3C40P / ES3C40P-NS 4 inch, ESP32-S3 N16R8. Kiểm tra đúng mã bo, sao lưu dữ liệu và đóng các ứng dụng giữ cổng COM trước khi nạp.

## Chọn đúng cách nạp

- **Cập nhật Mầm V3.0 / V3.1 tương thích.** Dùng trang nạp để kiểm tra bảng phân vùng. Nếu tự nạp, chỉ ghi [ứng dụng Mầm V3.1](bin/Mam_V3.1_0x10000.bin) ở `0x10000`, tắt **Erase All**. Cấu hình V3.0 có thể cần nhập lại.
- **Cài mới.** Chọn **Cài mới toàn bộ** trên trang nạp. Chế độ này xóa toàn bộ dữ liệu cũ và dùng đủ bốn tệp trong bảng. Chỉ tiếp tục sau khi sao lưu.
- Khi cổng USB không phản hồi, giữ BOOT, nhấn rồi thả RESET, sau đó thả BOOT. Chọn lại cổng và chờ xác minh xong mới rút cáp.

| Địa chỉ flash | Tệp | Chức năng |
| --- | --- | --- |
| `0x0000` | [bootloader.bin](bin/bootloader.bin) | Bộ khởi động ESP32-S3 |
| `0x8000` | [partitions.bin](bin/partitions.bin) | [Bảng phân vùng cho flash 16 MB](app3M_fat9M_16MB.csv) |
| `0xE000` | [boot_app0.bin](bin/boot_app0.bin) | Dữ liệu chọn ứng dụng khởi động |
| `0x10000` | [Mam_V3.1_0x10000.bin](bin/Mam_V3.1_0x10000.bin) | Ứng dụng Mầm ở phân vùng app0 |

**Không ghi tệp ứng dụng tại 0x0000.** Nếu trình nạp báo sai chip, dung lượng flash hoặc phân vùng, hãy kiểm tra lại model và bản sao lưu trước khi làm tiếp.

## Tự biên dịch

Mở [Mam/Mam.ino](Mam/Mam.ino) trong Arduino IDE, giữ tất cả tệp `.h` bên cạnh sketch.

| Thiết lập | Giá trị |
| --- | --- |
| Gói bo mạch | esp32 by Espressif Systems 2.0.17 |
| Board | ESP32S3 Dev Module |
| Flash Size | 16 MB |
| PSRAM | OPI PSRAM, 8 MB |
| USB CDC On Boot | Enabled |
| USB Mode | Hardware CDC and JTAG |
| Partition Scheme | `app3M_fat9M_16MB` |

Với Arduino CLI đã cài đúng gói bo, chạy từ thư mục gốc của kho.

```sh
arduino-cli compile --fqbn esp32:esp32:esp32s3:FlashSize=16M,PSRAM=opi,CDCOnBoot=cdc,USBMode=hwcdc,PartitionScheme=app3M_fat9M_16MB --output-dir build firmware/Mam
```

Tệp trong `bin/` là bản phát hành gốc khớp với trang nạp. Kết quả tự biên dịch nằm ở `build/` và có thể có mã băm khác do thông tin bản dựng. So sánh tệp phát hành với [SHA256SUMS.txt](../SHA256SUMS.txt) trước khi nạp thủ công.

## Tìm phần mã cần sửa

| Nhóm | Tệp |
| --- | --- |
| Khởi động, hiển thị và cảm ứng | [Mam.ino](Mam/Mam.ino), [orientation.h](Mam/orientation.h), [taps.h](Mam/taps.h) |
| Mèo, biểu cảm và bối cảnh | [garden.h](Mam/garden.h), [pet31.h](Mam/pet31.h), [scenes.h](Mam/scenes.h) |
| Micro, loa và hiệu ứng | [sound.h](Mam/sound.h), [synth.h](Mam/synth.h), [voices.h](Mam/voices.h) |
| Wi-Fi, thời tiết, Gemini | [network.h](Mam/network.h), [protocol.h](Mam/protocol.h) |
| Cài đặt, hồ sơ, lịch | [config_page.h](Mam/config_page.h), [vault.h](Mam/vault.h), [live_state.h](Mam/live_state.h) |

Hai tên model được khai báo trong V3.1 là `gemini-4-live` và `gemini-live-1`. Hãy đối chiếu [danh sách model của Google](https://ai.google.dev/gemini-api/docs/models) và quyền truy cập của dự án. Nếu tài khoản hỗ trợ `gemini-live-1`, bạn có thể chọn trực tiếp ở mục **Phiên bản Gemini**. Đổi model trong mã cần kiểm tra cả trang cấu hình và gói thiết lập gửi trong phiên Live.

Khóa API được nhập sau khi nạp bằng trang thiết lập của mạch. Không cần đưa thông tin Wi-Fi hoặc khóa vào mã nguồn. Hình, âm thanh và phông chữ dùng khi chạy đã được nhúng trong firmware.
