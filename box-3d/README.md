# Mầm Box V3 · Quạt C698 và loa 3525

[Trang dự án](../README.md) · [Hướng dẫn cơ khí chi tiết](HUONG_DAN.txt) · [Lắp tấm che đỉnh](Che_dinh/HUONG_DAN.txt)

![Phối cảnh hộp với tấm che đỉnh có khe microSD](Che_dinh/Mam_V3_Lap_che_dinh.png)

Vỏ chính rộng 122 mm, cao 80 mm, sâu 30 mm. Đo lại linh kiện thật trước khi in, đặc biệt là tai quạt và đầu dây. Tất cả STL dùng đơn vị **mm** và tỉ lệ **100%**.

## Chọn tệp để in

| Chi tiết | Tệp | Số bản in |
| --- | --- | ---: |
| Khung mặt trước | [Mam_Mat_truoc.stl](Phu_tung/Mam_Mat_truoc.stl) | 1 |
| Chân đế | [Mam_Chan_de.stl](Phu_tung/Mam_Chan_de.stl) | 2 |
| Hai nút B và R | [Mam_Nut_BOOT_RESET.stl](Phu_tung/Mam_Nut_BOOT_RESET.stl) | 1 bộ |
| Nắp sau và thanh giữ loa đặt sẵn trên cùng bàn in | [Mam_V3_Nap_va_thanh_giu.stl](Mam_V3_Nap_va_thanh_giu.stl) | 1 bộ |

Tệp chung có hai chi tiết rời, cần vùng in ít nhất 134,7 × 80 mm trước khi cộng viền bám bàn. Để in hai màu hoặc chia lượt, **thay dòng cuối** bằng [nắp sau](STL/Mam_V3_Nap_C698_3525.stl) và [thanh giữ loa](STL/Mam_V3_Giu_3525.stl), mỗi tệp một bản.

**Tấm che đỉnh tùy chọn.** Chọn một trong hai bản sau. Nếu đang nâng cấp từ vỏ C698 + 3020, hãy dùng tấm che V3 vì vị trí cửa gió đã thay đổi.

| Muốn thay thẻ khi đã ráp vỏ | Muốn che kín ô thẻ |
| --- | --- |
| [STL có khe microSD](Che_dinh/Mam_V3_Che_dinh_khe_SD.stl) · [STEP](Che_dinh/Mam_V3_Che_dinh_khe_SD.step) | [STL kín ô microSD](Che_dinh/Mam_V3_Che_dinh_kin_SD.stl) · [STEP](Che_dinh/Mam_V3_Che_dinh_kin_SD.step) |
| ![Tấm có khe](Che_dinh/Mam_V3_Lap_che_dinh.png) | ![Tấm kín ô thẻ](Che_dinh/Lap_kin_SD.png) |

## Thiết lập in gợi ý

Dùng PLA hoặc PETG, đầu phun 0,4 mm. Mở chế độ xem trước từng lớp trong phần mềm cắt lớp để kiểm tra các nhịp bắc cầu và phần tiếp xúc bàn.

| Chi tiết | Chiều cao lớp | Thành và độ đặc | Hướng đặt |
| --- | --- | --- | --- |
| Nắp và thanh giữ | 0,2 mm | 4 thành, 5 lớp trên và dưới, infill 20% | Mặt ngoài nắp áp bàn. Kiểm tra rãnh dây rút trước khi tắt support |
| Nút B/R | 0,12–0,16 mm | In đặc 100% | Gờ tròn ở đáy |
| Tấm che | 0,2 mm | 3 thành, 4 lớp trên và dưới | Logo úp xuống, gờ hướng lên, tắt support |

## Ráp vỏ

![Vị trí quạt, đường dây và thanh giữ loa nhìn từ trong nắp](Anh/Mam_V3_Lap_C698_3525.png)

1. **Rút USB và ngắt pin nếu có.** Thử đặt bo vào mặt trước, căn cổng và lỗ bắt vít. Dùng 4 vít tự ren nhựa 2,5 × 6 mm giữ bo.
2. Đặt nắp như hình, cửa dài hướng lên. Quạt C698 nằm **bên trái**, mặt hút tròn hướng về bo, cạnh thổi hướng vào cửa gió dài. Dán khung tĩnh bằng băng dính hai mặt khoảng 0,6 mm. Dẫn dây qua rãnh chữ U, để đầu USB cấp nguồn quạt ở ngoài.
3. Loa 3525 nằm **bên phải**, đặt dọc, mặt phát âm hướng vào chín khe. Chèn đệm mỏng ở mép cứng. Đặt thanh giữ chéo rồi bắt nhẹ 2 vít 2,5 × 6 mm đầu thấp, đường kính đầu tối đa 5,5 mm và cao tối đa 2,2 mm. Cắm dây loa vào **SPEAKER**.
4. Luồn nút B và R từ trong nắp ra ngoài, gờ lớn ở phía bo. Đối chiếu BOOT và RESET trên mạch, thử độ trượt rồi khép nắp. Kiểm tra đường dây và siết chéo 4 vít 2,5 × 16 mm. Lắp hai chân sao cho thoáng cửa gió dưới.
5. Nếu dùng tấm che, thử đưa thẻ vào và lấy ra trước khi dán. Căn hai gờ vào cửa gió, dán băng hai mặt mỏng khoảng 0,2 mm theo [hai vùng màu cam](Che_dinh/Vi_tri_dan_bang_keo.png). Chừa trống các khe gió.
6. Thử riêng quạt, kiểm tra tiếng cọ và luồng gió. Sau đó thử loa ở âm lượng thấp và thử micro. Nếu có chỗ cấn, tháo ra kiểm tra trước khi siết thêm.

[Chi tiết mặt trong](Anh/Nap_trong.png) · [Chi tiết mặt ngoài](Anh/Nap_ngoai.png)

## Chỉnh sửa thiết kế

- [Cụm vỏ STEP](CAD/Mam_V3_Box_C698_3525.step) dùng để xem các chi tiết khi lắp. Khi in, chọn STL riêng theo bảng trên.
- [Nắp sau STEP](CAD/Mam_V3_Nap_C698_3525.step) dùng để sửa bố trí quạt và loa.
- Mã dựng hình CadQuery 2.7 gồm [vỏ chính](Mam_V3_C698_3525.py) và [tấm che](Che_dinh/make.py). Nên chạy từng tệp trong thư mục làm việc trống để giữ nguyên các bản đã xuất.

Kiểm tra lưới cho thấy cả 8 tệp STL đều kín và có hướng mặt nhất quán. Tệp nắp kèm thanh giữ và tệp nút B/R có hai khối rời theo thiết kế. Chưa kiểm tra độ khít, độ ồn hay nhiệt độ trên bản in vật lý.
