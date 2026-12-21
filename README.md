# 🌱 Nuôi Mầm · Mèo ảo để bàn trên ESP32-S3

Mình muốn có một chú mèo ngồi cạnh màn hình máy tính, thỉnh thoảng ngáp dài, đòi ăn và nhắc mình đứng dậy uống nước. Thế là **Mầm** ra đời. Mầm là một chú mèo cam có hai chiếc lá trên đầu. Vuốt nhẹ thì Mầm lim dim mắt. Chạm liên tục năm lần, bạn sẽ thấy Mầm quay lưng dỗi một lúc.

Dự án này gồm **firmware Mầm V3.1** và **vỏ in 3D Mầm Box V3**. Sau khi nạp và thiết lập, mạch chạy độc lập bằng nguồn USB-C. Bạn có thể chơi với Mầm ngoại tuyến hoặc kết nối Wi-Fi để trò chuyện bằng tiếng Việt qua Gemini Live.

<p align="center">
  <img src="docs/media/Mam.gif" width="480" alt="Mô phỏng mèo Mầm trong các khung cảnh từ bình minh đến giờ đi ngủ">
</p>

<p align="center">
  <strong><a href="https://nuoi-mam.laceygoby65.chatgpt.site">Chơi thử và nạp qua USB</a></strong> ·
  <a href="firmware/">Firmware và mã nguồn</a> ·
  <a href="box-3d/">Vỏ in 3D</a> ·
  <a href="docs/media/Mam_V3.1_Xem_thu.mp4">Video 39 giây</a>
</p>

> **Bản thử nghiệm.** Hình động được dựng từ bộ vẽ của firmware. Ảnh vỏ là phối cảnh CAD. Mã đã biên dịch cho ESP32-S3 và các lưới STL đã được kiểm tra trên máy tính. V3.1 vẫn cần thử trên mạch thật, xác nhận cuộc gọi Gemini và in thử vỏ.

## Thử nuôi Mầm

- **Chăm mèo.** Cho ăn, chạm trúng bóng ba lần, vuốt đầu hoặc cù bụng. Khi bạn để Mầm yên đủ lâu, mèo sẽ cuộn tròn ngủ.
- **Đổi diện mạo.** Chạm đồng hồ, mở **Tủ đồ** rồi thử mũ, kính, vòng cổ và đồ chơi.
- **Học cùng nhau.** Bật Pomodoro 25 phút làm việc, 5 phút nghỉ. Có cả đếm ngược, tiếng mưa, sóng biển, báo thức và nhắc uống nước.
- **Nhìn ra ngoài trời.** Cảnh nền đổi theo giờ Việt Nam và dữ liệu thời tiết khu vực. Buổi tối có đom đóm, đêm khuya Mầm vào phòng ngủ và giảm sáng.
- **Trò chuyện.** Chạm **Live** để bắt đầu. Khi Mầm nói, miệng chuyển động theo âm lượng. Bạn có thể lưu tối đa bốn ghi nhớ ngắn nếu bật tính năng này.

Bạn có thể [chơi ngay trong trình duyệt](https://nuoi-mam.laceygoby65.chatgpt.site/#demo) trước khi mua linh kiện. Demo cho phép vuốt mèo, cho ăn và đổi cảnh nắng, mưa, đêm. Tính năng trò chuyện dùng micro và loa trên thiết bị thật.

## Chuẩn bị linh kiện

| Linh kiện | Số lượng | Thông số dùng trong dự án |
| --- | ---: | --- |
| [LCDWiki ES3C40P hoặc ES3C40P-NS](https://www.lcdwiki.com/4.0inch_ESP32-S3_Display) | 1 | ESP32-S3 N16R8, flash 16 MB, PSRAM OPI 8 MB, màn hình cảm ứng 4 inch 480 × 320 |
| Loa thụ động 3525 | 1 | 35 × 25 × 6,2 mm, 4 Ω, 3 W, đầu 2 chân bước 1,25 mm |
| Quạt Toshiba C698 | 1 | 70 × 70 × 7 mm, bản có đầu cấp nguồn USB 5 V riêng |
| Cáp USB-C truyền dữ liệu | 1 | Dùng khi nạp. Sau đó cấp nguồn 5 V ổn định cho mạch |
| Vít tự ren nhựa 2,5 × 6 mm | 6 | 4 vít cho bo và 2 vít đầu thấp cho thanh giữ loa |
| Vít tự ren nhựa 2,5 × 16 mm | 4 | Cố định nắp sau |
| Vật liệu lắp vỏ | 1 bộ | PLA hoặc PETG, băng dính hai mặt, đệm mềm cho loa |

**Kiểm tra mã bo trước khi nạp.** Các bo ESP32-S3 có cùng kích cỡ màn hình có thể dùng chân tín hiệu khác nhau. Kích thước quạt và loa trong bảng là căn cứ để chọn đúng bản vỏ.

## Nạp firmware và chạy lần đầu

Nên thử màn hình, loa và micro trên bàn trước khi đóng vỏ.

1. Ngắt nguồn, cắm loa vào cổng **SPEAKER**. Cổng **BAT** dành cho pin.
2. Kết nối mạch với máy tính bằng cáp dữ liệu. Đóng Serial Monitor và các ứng dụng đang giữ cổng COM.
3. Mở [trang nạp Nuôi Mầm](https://nuoi-mam.laceygoby65.chatgpt.site) bằng Chrome hoặc Edge trên máy tính. Bấm **Nạp firmware** và chọn chế độ theo bảng dưới.
4. Xác nhận đúng mã mạch, chọn cổng USB và chờ kiểm tra. Xem lại chế độ trước khi bấm ghi. Giữ nguyên cáp đến khi trang báo xác minh thành công.
5. Nếu mạch chưa tự khởi động, nhấn **RESET**. Chạm hai dấu cộng nếu màn hình yêu cầu hiệu chỉnh. Tạo và xác nhận PIN 8 số hoặc nhập PIN đã có.

| Tình trạng mạch | Chế độ nạp |
| --- | --- |
| Đang chạy Mầm V3.0 hoặc V3.1, bảng phân vùng phù hợp | **Cập nhật** chỉ ghi ứng dụng tại `0x10000`. Nên sao lưu trước vì có thể phải nhập lại cấu hình. |
| Mạch trống hoặc đang chạy dự án khác | **Cài mới toàn bộ** ghi cả bộ khởi động và bảng phân vùng. Thao tác này **xóa toàn bộ flash**. |

Nếu bạn muốn tự biên dịch hoặc nạp thủ công, xem [hướng dẫn firmware và địa chỉ ghi](firmware/README.md). Tệp ứng dụng đơn lẻ chỉ dùng để cập nhật.

### Kết nối điện thoại và Gemini

1. Chạm đồng hồ nhỏ rồi chọn **Điện thoại** nếu màn hình thiết lập chưa hiện.
2. Dùng điện thoại kết nối mạng `Mam-Setup` với mật khẩu 10 số hiện trên mạch. Giữ kết nối dù máy báo mạng này không có Internet.
3. Mở `http://192.168.4.1/` trong trình duyệt. Nhập Wi-Fi 2,4 GHz. Nếu muốn trò chuyện, dùng khóa riêng từ [Google AI Studio](https://aistudio.google.com/apikey) và chọn model Live mà tài khoản hỗ trợ.
4. Chọn **Lưu và khởi động lại**. Nhập PIN, chờ đồng hồ đồng bộ. Mở **Nghe thử** để kiểm tra loa, sau đó nhấn **Live** và đợi dòng *Mầm đang nghe*.

Mỗi lần mất nguồn, bạn cần mở lại PIN để dùng mạng và lịch nhắc. Câu “Mầm ơi” chưa kích hoạt nghe nền ở V3.1.

## In và lắp Mầm Box V3

<p align="center">
  <img src="box-3d/Anh/Mam_V3_Lap_C698_3525.png" width="49%" alt="Mặt trong nắp sau với quạt C698 bên trái và loa 3525 bên phải">
  <img src="box-3d/Anh/Nap_ngoai.png" width="49%" alt="Mặt ngoài nắp sau với khe gió, khe loa và nút BOOT, RESET">
</p>

Vỏ có kích thước **122 × 80 × 30 mm** khi chưa tính chân đế, nút và tấm che. Nếu in từ đầu, bạn cần một mặt trước, hai chân, một bộ nút B/R, một nắp sau và một thanh giữ loa. Có thể gắn thêm tấm che đỉnh có khe microSD hoặc bản che kín ô thẻ.

**[Mở danh sách STL, tệp STEP và hướng dẫn lắp từng bước](box-3d/README.md)**

## Khi gặp trục trặc

| Hiện tượng | Cách kiểm tra |
| --- | --- |
| Máy tính không nhận mạch | Thử cáp dữ liệu khác. Giữ BOOT, nhấn rồi thả RESET, thả BOOT và chọn lại cổng. |
| Chạm bị lệch hoặc ngược | Giữ BOOT khoảng 2 giây ở màn hình PIN hoặc màn hình mèo để hiệu chỉnh lại. |
| Điện thoại không còn thấy Mam-Setup | Mạng tạm đóng sau 5 phút. Mở lại mục Điện thoại và dùng mật khẩu mới. |
| Mầm không nghe hoặc không nói | Thử loa ở âm lượng thấp, kiểm tra đầu SPEAKER và trạng thái khóa micro. |
| Live ngắt hoặc báo lỗi 1008 | Kiểm tra giờ, mạng, quyền sử dụng model và hạn mức API. Xem lý do đóng phiên trước khi kết nối lại. |

## Quyền riêng tư và giới hạn

- Dùng khóa riêng cho thiết bị và giữ kín PIN. Chỉ nhập khóa khi kết nối trực tiếp với trang cài đặt nội bộ của Mầm ở nơi riêng tư. Không đưa khóa, mật khẩu hoặc bản sao flash cá nhân lên GitHub.
- Khi dùng Live, âm thanh lúc mic bật, hồ sơ và ghi nhớ có thể được gửi đến Gemini. Ghi nhớ bằng giọng nói mặc định tắt. Có thể khóa micro trong menu đồng hồ. Tài khoản Gemini có thể phát sinh phí.
- Nhiệt độ lấy từ [Open-Meteo](https://open-meteo.com/) theo vị trí cài đặt. Muốn đo nhiệt độ ngay trong phòng cần cảm biến riêng.

## Tài liệu và đóng góp

- [Ghi chú phát hành V3.1](docs/RELEASE_V3.1.md)
- [Cách dùng Mầm, cài lịch và quản lý dữ liệu](docs/SU_DUNG.md)
- [Ảnh giao diện](docs/media/Mam_V3.1_Giao_dien.png) · [Các màn hình cài đặt](docs/media/Cai_dat.png) · [Nghe giọng nhắc](docs/media/Mam_V3.1_Giong_nhac.wav)
- [Nguồn tham khảo và ghi công](docs/CREDITS.txt) · [Giấy phép phông chữ Nunito](docs/OFL.txt) · [Mã kiểm tra SHA-256](SHA256SUMS.txt)

Nếu bạn đã ráp một bé Mầm, mình rất muốn xem góc bàn của bạn! Khi báo lỗi, hãy ghi mã bo, phiên bản firmware, các bước tái hiện và ảnh đã che thông tin riêng. Với lỗi lắp vỏ, hãy kèm loại nhựa, chiều cao lớp in và vị trí bị cấn.
