# Sử dụng Mầm V3.1

[Trang chính](../README.md) · [Nạp và biên dịch](../firmware/README.md) · [In vỏ](../box-3d/README.md)

![Menu của Mầm trên mạch](media/Cai_dat.png)

## Kết nối điện thoại

Sau khi hiệu chỉnh cảm ứng, tạo mã PIN **8 chữ số** và nhập lại để xác nhận. Ghi lại mã ở nơi riêng tư. Sau mỗi lần khởi động, nhập PIN trên mạch để mở kết nối và lịch nhắc.

- Từ màn hình chính, chạm đồng hồ nhỏ bên trái rồi chọn Điện thoại. Nếu đang chơi hoặc đang Live, thoát trước. Màn hình Mầm hiển thị tên Wi-Fi Mam-Setup và mật khẩu ngẫu nhiên 10 chữ số. Đây là mật khẩu kết nối tạm thời, khác PIN mở khóa.

- Điện thoại kết nối Mam-Setup, chọn ở lại mạng dù không có Internet. Gõ `http://192.168.4.1/` vào thanh địa chỉ. Trang cài đặt dùng HTTP nội bộ, chỉ mở khi cần ở nơi riêng tư. Mạng tạm đóng sau 5 phút hoặc khi chạm Đóng. Nếu bị chuyển mạng, tạm tắt dữ liệu di động hoặc VPN trên điện thoại.

- Nhập Wi-Fi gia đình 2,4 GHz. Nếu đã có mạng, để trống cả hai ô tên và mật khẩu để giữ nguyên. Nhập Gemini API key từ [Google AI Studio](https://aistudio.google.com/apikey) hoặc để trống để giữ khóa cũ. Kiểm tra quyền truy cập của dự án trước khi chọn `gemini-live-1` hoặc `gemini-4-live`.

- Chọn thành phố hoặc chọn mục nhập tọa độ và nhập cặp tọa độ theo dạng `10.78,106.70`. Chỉ cần tọa độ gần đúng. Mầm không tự đo nhiệt độ tại phòng.

- Nhập tên, sinh nhật, sở thích và điều quan trọng cần nhớ. Ví dụ tính cách có thể dùng “Hãy trả lời ngắn gọn, nói chuyện nhẹ nhàng và nhắc mình nghỉ sau mỗi buổi học.” Nếu cần làm mới dữ liệu, dùng ô xóa hồ sơ hoặc xóa ghi nhớ. Để trống các trường thông thường sẽ giữ dữ liệu cũ.

- Cài giờ báo thức, giờ học, giờ làm và dự báo buổi sáng theo giờ Việt Nam. Mỗi loại có một khung giờ lặp hằng ngày. Chọn Tắt để bỏ lịch. Có thể đặt nhắc uống nước cách 30, 60, 90 hoặc 120 phút, từ 08:00 đến trước 21:00. Mặc định chỉ bật dự báo lúc 07:00 nếu có dữ liệu.

- Bấm Lưu và khởi động lại. Điện thoại trở về Wi-Fi thường. Nhập PIN trên mạch. Kiểm tra Trợ lý → Lịch nhắc. Lần đầu nên đặt báo thức sau giờ hiện tại 3–5 phút để đủ thời gian khởi động và đồng bộ.

## Chơi với Mầm

![Mầm trong các khung cảnh và chế độ đồng hồ](media/Mam_V3.1_Giao_dien.png)

- Di chuyển ngón tay trên nền hoặc hai bên mèo để mắt nhìn theo. Vuốt vùng đầu để Mầm nhắm mắt. Vuốt bụng để Mầm giật mình hoặc ngại. Chạm nhanh khoảng 5 lần vào mèo để xem Mầm quay lưng vài giây.

- Khi để yên, Mầm có thể vẫy đuôi, liếm chân, ngáp, lăn một vòng hoặc vươn vai. Chạm mèo để đánh thức. Mầm tự ngủ sau 5 phút không tương tác ở màn hình chính, khoảng 30 giây trong giờ trưa hoặc phòng đêm và khoảng 90 giây khi trời nóng. Không tự ngủ khi đang Live hoặc chơi.

- Chạm đồng hồ → Tủ đồ. Bật hoặc tắt mũ, kính, vòng cổ, đổi cá thành bánh, đổi bóng thành bướm và thay vật trang trí phòng đêm. Các ô màu xanh là lựa chọn đang bật. Bấm Quay lại để xem. Một số phụ kiện chỉ hiện khi mèo đang thức.

- Chạm đồng hồ → Nghe thử để kiểm tra loa. Chạm một trong năm vạch để chọn âm lượng. Vẫn dùng loa thụ động cắm đúng cổng SPEAKER như V3.0. Ngắt nguồn trước khi đổi dây. Dùng nguồn USB-C 5 V ổn định.

- Giao diện đổi cảnh theo giờ Việt Nam
  - 05:00–07:00  Bình minh, chim bay khi không mưa.
  - 07:00–11:00  Nắng sáng và mây trôi.
  - 11:00–14:00  Nắng trưa, Mầm nghỉ nếu để yên.
  - 14:00–17:00  Nắng chiều và lá rơi.
  - 17:00–18:30  Hoàng hôn cam tím.
  - 18:30–22:00  Trăng, sao và đom đóm khi trời quang.
  - 22:00–05:00  Phòng ngủ, tự giảm đèn nền và âm lượng. Màn hình vẫn sáng đủ để thao tác.

- Trời từ 32 °C có quạt, từ 20 °C trở xuống có chăn. Mưa có giọt nước trượt trên nền, giông có chớp ngắn. Khung cảnh lễ hội hiện dịp Halloween 27–31/10, Giáng sinh 20–26/12 và quanh mùng một Tết theo bảng năm 2026–2035. Có lời chúc theo ngày sinh.

- Mầm dùng thời gian NTP và dữ liệu khu vực của Open-Meteo. Tải thời tiết khoảng 15 phút/lần khi rảnh, có thể hoãn khi đang Live. Sau một giờ chưa cập nhật được thì ngừng dùng dữ liệu cũ. Trong ngày mất Wi-Fi, đồng hồ tiếp tục chạy nếu mạch đã lấy giờ và còn nguồn.

## Live, trí nhớ và quyền riêng tư

- Chạm Live, chờ Mầm đang nghe rồi nói. Mầm đổi biểu cảm theo từ khóa trong phần lời đáp tiếng Việt Gemini gửi về. Khẩu hình theo độ lớn âm thanh. Bộ nhận biết cảm xúc có thể hiểu sai câu phức tạp.

- Ghi nhớ qua giọng nói mặc định tắt. Bật trong trang Điện thoại nếu muốn. Khi Live, nói một câu bắt đầu bằng “Ghi nhớ…” hoặc “Mầm ơi, ghi nhớ…”. Ví dụ “Ghi nhớ thứ sáu mình có buổi thuyết trình.” Chờ phản hồi và thông báo Đã ghi nhớ. Nếu Gemini phiên âm không đúng, hãy nhập ghi chú trực tiếp trên điện thoại.

- Mầm giữ 4 ghi nhớ gần nhất, mỗi mục tối đa 171 byte UTF-8, mục mới thay mục cũ nhất. Nội dung được đưa vào các phiên Live sau. Tắt ghi nhớ chỉ ngừng lưu mới. Để bỏ dữ liệu đã lưu, chọn Xóa ghi nhớ từ cuộc trò chuyện trên điện thoại. Mầm không tự đặt lịch từ ghi nhớ và không lưu toàn bộ lịch sử chat.

- Hồ sơ, các ghi nhớ và âm thanh khi bật mic được gửi đến Gemini trong Live. Dịch vụ có thể tính phí. Không nhập khóa hoặc thông tin nhạy cảm vào hồ sơ. Khi chưa chạm Live, ứng dụng không gửi âm thanh mic lên Gemini.

- Ngắt lời ngay bằng nút giữa khi Mầm nói. Có thể bật thử ngắt lời bằng âm thanh lớn trong trang Điện thoại. Khi đó, phần mềm so sánh mức mic với loa ngay trên mạch. Âm thanh lớn kéo dài có thể làm Mầm ngừng nói. Đợi Mầm chuyển về nghe rồi nói tiếp. Đây là phát hiện mức âm, không phân biệt được tiếng người với tiếng ồn. Tắt chế độ thử nếu loa gần mic gây ngắt nhầm.

- “Mầm ơi” chưa phải từ đánh thức. Chưa có kết quả kiểm thử nhận diện tiếng Việt trên mạch thật nên bản này không lắng nghe từ khóa nền. Dùng nút Live để bắt đầu.

- Tắt mic trong Live có tác dụng cho phiên hiện tại. Để khóa lâu dài, kết thúc Live, chạm đồng hồ rồi chạm Mic cho phép cho đến khi thấy Mic đã khóa. Trạng thái này được lưu qua khởi động và chặn mở Live. Khóa phần mềm kết hợp lệnh tắt ADC, micro vẫn được cấp nguồn.

- Khi mất Wi-Fi, mạch tự tìm lại mạng đã lưu. Nếu Gemini bị gián đoạn tạm thời, thử kết nối lại tối đa 3 lần, chờ lần lượt 1, 2, 4 giây và thêm thời gian đợi Wi-Fi nếu cần. Khi mic đang tắt, bật mic để tiếp tục. Lỗi khóa, hạn mức hoặc 1008 chưa rõ lý do sẽ dừng. Mỗi phiên kéo dài tối đa 10 phút như V3.0. Khi mạng đã về mà phiên đã kết thúc, chạm Live để mở lại.

## Trợ lý để bàn

- Chạm đồng hồ nhỏ → Đồng hồ để hiện toàn màn hình. Chạm lại để thoát.

- Chạm đồng hồ nhỏ → Trợ lý → Pomodoro. Mầm lặp 25 phút tập trung, 5 phút nghỉ đến khi bấm Dừng. Hẹn giờ và Pomodoro dùng chung một bộ đếm, cần dừng chế độ hiện tại trước khi đổi.

- Đếm ngược cho phép chọn 1–99 phút bằng dấu trừ và cộng, sau đó chạm Bắt đầu. Trở lại màn hình mèo vẫn đếm. Bộ đếm đang chạy không được khôi phục sau khi khởi động lại.

- Tiếng mưa hoặc Sóng biển là âm nền được tổng hợp trên mạch. Chạm lại để tắt. Âm nền tự ngừng trong Live để tránh vọng tiếng.

- Lịch nhắc hiển thị các mốc đã cài. Lời nhắc tiếng Việt có sẵn trong firmware. Báo thức lặp khoảng 7 giây/lần, tối đa 1 phút. Chạm thông báo để dừng. Các nhắc khác tự đóng sau khoảng 14 giây. Nếu trùng giờ thì lần lượt hiển thị.

- Dự báo hiển thị thời tiết chính cùng nhiệt độ thấp nhất và cao nhất trong ngày. Giọng nói thông báo có dự báo, các số liệu được đọc trên màn hình. Nếu chưa có dữ liệu hợp lệ, mạch chờ tối đa 1 giờ sau giờ hẹn.

- Lịch hằng ngày cần mạch đang bật, đã mở PIN và đã đồng bộ giờ. Sau khi mất nguồn phải mở lại PIN và chờ mạng. Không dùng bản thử nghiệm như báo thức duy nhất cho việc quan trọng.

## Dữ liệu và khắc phục sự cố

- Trạng thái mèo, chỉ số và lịch sử lựa chọn được ghi khi có thay đổi khoảng 15 giây. Mất nguồn ngay sau thao tác có thể làm mất lần thay đổi cuối. Tủ đồ lưu khi thoát trang. Âm lượng lưu khi trở lại màn hình chính. Chế độ ngủ tự động không ghi đè trạng thái ngủ thủ công.

- Wi-Fi, API key, hồ sơ, ghi nhớ và lịch được lưu bằng AES-256-GCM. Khóa dẫn xuất từ PIN bằng PBKDF2-HMAC-SHA256 với salt riêng, 40.000 vòng. Sau 5 lần nhập PIN sai, giao diện tạm dừng 30 giây. PIN ngắn vẫn có giới hạn bảo vệ. Bản này không bật Secure Boot hay mã hóa toàn chip. Chỉ dùng khóa riêng cho thiết bị cá nhân và giới hạn dịch vụ, ngân sách trên tài khoản Google.

- Mầm xóa mục cấu hình cũ sau khi lưu bản mã hóa. Thao tác đó không đảm bảo xóa mọi dấu vết cũ trong flash. Nếu từng lưu khóa bằng V3.0, nên thay khóa sau nâng cấp. Trước khi giao mạch cho người khác, thu hồi khóa cũ trong AI Studio.

- Quên PIN thì chạm Đặt lại một lần, nhấc tay rồi giữ lại nút Đặt lại 4 giây. Thao tác này xóa cấu hình mạng, khóa, hồ sơ, ghi nhớ và lịch. Sau khi máy khởi động lại, tạo PIN mới rồi cấu hình lại. Đừng thực hiện nếu vẫn cần giữ dữ liệu. Không có PIN mặc định.

- Lỗi mic hoặc loa thì kiểm tra Nghe thử, nguồn, dây và trạng thái Mic đã khóa. Mất kết nối thì kiểm tra đồng hồ, Wi-Fi 2,4 GHz, khóa và hạn mức Gemini. Khi ứng dụng tự khởi động lại sau lỗi chờ quá lâu, nhập PIN để khôi phục dịch vụ. Không chia sẻ PIN, mã Mam-Setup hoặc API key.

- Muốn quay lại V3.0, nạp tệp ứng dụng V3.0 trên cùng mạch ở 0x10000. Phiên bản cũ không đọc được cấu hình mã hóa V3.1. Hãy nhập lại thông tin nếu cần và lưu ý V3.0 lưu khóa ở dạng chưa mã hóa.
