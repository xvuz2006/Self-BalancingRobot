**ĐẠI HỌC QUỐC GIA THÀNH PHỐ HỒ CHÍ MINH TRƯỜNG ĐẠI HỌC CÔNG NGHỆ THÔNG TIN KHOA KỸ THUẬT MÁY TÍNH** 



**BÁO CÁO ĐỒ ÁN MÔN THIẾT KẾ HỆ THỐNG NHÚNG ĐỀ TÀI: ROBOT TỰ CÂN BẰNG ĐIỀU KHIỂN TỪ XA** 

**Lớp: CE224.R13 Giảng viên hướng dẫn: Trần Ngọc Đức Nhóm: TTHH** 

Lã Minh Hoàng – 24520537 Huỳnh Gia Hưng – 24520589 Nguyễn Mai Trúc – 24521870 Đoàn Huỳnh Bích Tuyền – 24521957 

**TP. Hồ Chí Minh, 2026** 

## **LỜI CẢM ƠN** 

Trong quá trình học tập và thực hiện đồ án môn Thiết kế hệ thống nhúng (CE224.R13) với đề tài “Robot tự cân bằng điều khiển từ xa”, nhóm TTHH đã có cơ hội vận dụng những kiến thức được học vào một sản phẩm thực tế. Đây là dịp để nhóm hiểu rõ hơn mối liên hệ giữa thiết kế cơ khí, phần cứng điện tử, lập trình vi điều khiển và thuật toán điều khiển tự động. 

Trước hết, chúng em xin gửi lời cảm ơn chân thành đến thầy Trần Ngọc Đức, giảng viên phụ trách môn Thiết kế hệ thống nhúng. Những kiến thức và định hướng của thầy trong suốt môn học đã giúp nhóm có nền tảng để tiếp cận đề tài, lựa chọn giải pháp kỹ thuật và triển khai hệ thống. Qua quá trình làm đồ án, chúng em hiểu thêm về cách tổ chức chương trình trên STM32, xử lý tín hiệu cảm biến, điều khiển động cơ và truyền nhận dữ liệu giữa các thiết bị. 

Đồ án cũng mang đến cho nhóm nhiều kinh nghiệm thực tế trong việc lựa chọn linh kiện, lắp ráp robot, kiểm tra kết nối phần cứng và tinh chỉnh bộ điều khiển PID. Trong quá trình thử nghiệm, nhóm gặp không ít khó khăn như robot rung mạnh, mất cân bằng khi di chuyển nhanh và hoạt động chưa đồng đều giữa hai bánh xe. Việc cùng nhau tìm hiểu nguyên nhân, thử các phương án khắc phục và điều chỉnh từng tham số đã giúp các thành viên củng cố kiến thức chuyên môn, đồng thời rèn luyện khả năng phối hợp và giải quyết vấn đề. 

Nhóm xin cảm ơn sự nỗ lực và tinh thần trách nhiệm của tất cả các thành viên trong quá trình thực hiện. Mỗi thành viên đã đảm nhận những nhiệm vụ khác nhau, từ chuẩn bị linh kiện, lắp ráp, phát triển mã nguồn đến sửa lỗi phần cứng và kiểm thử, góp phần đưa robot đến trạng thái có thể tự cân bằng và điều khiển từ xa. 

Mặc dù đã cố gắng hoàn thiện sản phẩm và báo cáo, do hạn chế về thời gian và kinh nghiệm, nhóm vẫn chưa thể kiểm chứng đầy đủ một số thông số cơ khí và kết quả thực nghiệm. Chúng em mong nhận được những nhận xét, góp ý của thầy để có thể tiếp tục hoàn thiện bộ điều khiển, cải thiện kết cấu robot và nâng cao chất lượng sản phẩm trong các đồ án sau. 

Chúng em xin chân thành cảm ơn! 

2 

## **MỤC LỤC** 

|**LỜI CẢM ƠN............................................................................................................**2|
|---|
|**DANH MỤC HÌNH ẢNH VÀ BẢNG BIỂU...........................................................**5|
|**1. TÓM TẮT..............................................................................................................**6|
|**2. CƠ KHÍ..................................................................................................................**6|
|2.1. Kết cấu tổng thể..............................................................................................6|
|2.2. Bảng thông số cơ khí......................................................................................6|
|2.3. Cách xác định trọng tâm và mômen quán tính...............................................7|
|2.4. Hình ảnh robot................................................................................................8|
|**3. PHẦN CỨNG........................................................................................................**8|
|3.1. Bảng linh kiện và lựa chọn thiết kế................................................................8|
|3.2. Sơ đồ khối và luồng tín hiệu...........................................................................9|
|3.3. Cấu hình ngoại vi...........................................................................................9|
|3.4. Sơ đồ nguyên lý cấp module..........................................................................9|
|**4. MÔ HÌNH HÓA..................................................................................................**11|
|4.1. Mô hình con lắc ngược đơn giản..................................................................11|
|4.2. Không gian trạng thái và mô hình trong chương trình.................................12|
|4.3. Thiết kế điều khiển LQR và khởi tạo PID....................................................13|
|4.4. Kịch bản mô phỏng bổ sung.........................................................................14|
|4.5. Mô phỏng bám tốc độ và nhận xét...............................................................15|
|**5. BỘ ĐIỀU KHIỂN................................................................................................**16|
|5.1. Ước lượng góc nghiêng và vận tốc...............................................................16|
|5.2. Điều khiển Cascade PID...............................................................................16|
|5.3. Làm mềm vùng cân bằng và bù động cơ......................................................17|
|5.4. So sánh PID mô phỏng và thực tế................................................................18|
|5.5. Góc nghiêng đo từ robot thật........................................................................19|
|**6. ĐIỀU KHIỂN TỪ XA.........................................................................................**20|
|6.1. Thông số truyền thông và luồng lệnh...........................................................20|
|6.2. Tập lệnh và chế độ vận hành........................................................................20|
|6.3. Failsafe và máy trạng thái hữu hạn...............................................................21|
|6.4. Kết quả thử nghiệm failsafe.........................................................................21|
|**7. KẾT QUẢ THI....................................................................................................**22|
|7.1. Bảng kết quả các lượt chạy...........................................................................22|
|**8. PHÂN TÍCH........................................................................................................**22|
|8.1. Đánh giá kết quả và sự cố kỹ thuật...............................................................22|



3 

|8.2. Hạn chế kỹ thuật...........................................................................................23|
|---|
|**9. BÀI HỌC VÀ CẢI TIẾN....................................................................................**23|
|9.1. Bài học kinh nghiệm.....................................................................................23|
|9.2. Đề xuất cải tiến.............................................................................................23|
|**10. PHÂN CÔNG CÔNG VIỆC............................................................................**24|
|**11. TÀI LIỆU THAM KHẢO VÀ PHỤ LỤC......................................................**25|
|**PHỤ LỤC A. BẢNG PHÂN BỔ CHÂN PHẦN CỨNG......................................**26|
|**PHỤ LỤC B. MÃ NGUỒN VÀ MÔ PHỎNG......................................................**27|
|B.1. Cấu trúc và nhiệm vụ của mã nguồn...........................................................27|
|B.2. Tập lệnh điều khiển và chẩn đoán...............................................................28|
|B.3. Hướng dẫn chạy mô phỏng bổ sung............................................................29|
|**PHỤ LỤC C. DỮ LIỆU LOG................................................................................**29|
|**PHỤ LỤC D. HÌNH ẢNH VÀ VIDEO.................................................................**29|
|**PHỤ LỤC E. KHAI BÁO SỬ DỤNG CÔNG CỤ AI..........................................**29|



4 

## **DANH MỤC HÌNH ẢNH VÀ BẢNG BIỂU** 

Hình 2.1. Robot kèm vật chuẩn kích thước 

Hình 3.1. Sơ đồ khối hệ thống 

Hình 3.2. Sơ đồ đấu nối cấp module 

Hình 4.1. Mô hình con lắc ngược 

Hình 4.2–4.4. Đáp ứng mô phỏng LQR 

Hình 5.1. Sơ đồ Cascade PID 

Hình 5.2. Đặc tuyến Soft-Zone 

Hình 5.3. Đáp ứng góc nghiêng θ(t) và xung PWM từ telemetry 100 Hz Hình 6.1. Luồng trạng thái vận hành 

Bảng 2.1. Thông số cơ khí 

Bảng 3.1–3.2. Linh kiện và cấu hình ngoại vi 

Bảng 4.1–4.2. Ma trận và kết quả LQR 

Bảng 5.1–5.2. Tham số PID và quá trình tinh chỉnh 

Bảng 6.1–6.3. Thông số BLE, tập lệnh và failsafe 

Bảng 7.1. Kết quả thi đấu Bảng 8.1. Phân tích sự cố Bảng 10.1. Phân công công việc Bảng A.1. Phân bổ chân; Bảng B.1–B.2. Mã nguồn và lệnh 

5 

## **1. TÓM TẮT** 

Đồ án trình bày quá trình thiết kế và chế tạo robot hai bánh tự cân bằng, điều khiển từ xa qua Bluetooth năng lượng thấp (Bluetooth Low Energy – BLE) của nhóm TTHH. Robot sử dụng STM32F401CCU6 làm bộ xử lý trung tâm, MPU6050 kết hợp bộ lọc Kalman một chiều để ước lượng góc nghiêng, hai động cơ GA25-370 có encoder và mạch cầu H TB6612FNG. ESP32-S3 tiếp nhận lệnh từ điện thoại và chuyển tiếp đến STM32 qua UART. Nhóm xây dựng mô hình con lắc ngược dựa trên các thông số cơ khí ước lượng, sử dụng mô phỏng Python để lựa chọn bộ tham số điều khiển ban đầu, sau đó tinh chỉnh thủ công do kết quả áp dụng trên robot thật chưa khả quan. Bộ điều khiển hai vòng nối tiếp (Cascade PID) chạy ở 100 Hz, với bộ tham số cuối Kp = 40,0; Ki = 0; Kd = 1,40; sKp = 28,0; sKi = 2,50. Robot có khả năng tự cân bằng và điều khiển di chuyển; nhóm đã kiểm tra việc giữ thăng bằng khi mất BLE và ngắt động cơ khi robot ngã. Hạn chế còn lại là sự khác biệt tốc độ tiến/lùi và hiện tượng một bánh bị khựng. Kết quả thi: nhóm hoàn thành bài thi trong 1 lượt chạy với tổng thời gian chính thức 5 phút (300 giây, 0 giây phạt) và đạt hạng 7 chung cuộc. Mã nguồn, mô phỏng và log được công bố tại https://github.com/CBG6682/self_balancing_car. 

## **2. CƠ KHÍ** 

## **2.1. Kết cấu tổng thể** 

Robot có hai bánh chủ động đồng trục, thân xe mang mạch điều khiển, cảm biến, driver và nguồn. Hai động cơ GA25 có encoder được bố trí hai bên để tạo lực tịnh tiến và quay bằng chênh lệch tốc độ. Nhóm lựa chọn linh kiện và lắp ráp xe theo cấu hình đã lưu trong dự án [1]. MPU6050 gắn trên thân để phản ánh góc nghiêng; dây điện được hàn nối trực tiếp giữa các module. Kết cấu cần hạn chế độ rơ, giữ chắc pin và cảm biến, tránh thay đổi vị trí trọng tâm trong khi chạy. 

## **2.2. Bảng thông số cơ khí** 

Bảng 2.1 tổng hợp tám đại lượng trong cấu hình của nhóm. Các giá trị vật lý là thông số ước lượng dùng khi xây dựng mô hình, chưa được đo và kiểm chứng đầy đủ trên robot thật. Do đó, kết quả ở mục 4 mang tính tham khảo thiết kế, không được xem là kết quả nhận dạng thực nghiệm. 

_Bảng 2.1. Thông số cơ khí và truyền động._ 

|**Ký**<br>**hiệu**|**Thông số**|**Giá trị**|**Cơ sở xác định**|
|---|---|---|---|
|M|Khối lượng thân|0,610 kg|Ước lượng trong YAML|



6 

|**Ký**<br>**hiệu**|**Thông số**|**Giá trị**|**Cơ sở xác định**|
|---|---|---|---|
|m|Khối lượng tương đương<br>hai bánh|0,120 kg|Ước lượng trong YAML|
|R|Bán kính bánh|0,0325 m|Đường kính danh định 65 mm|
|l|Khoảng cách trục bánh –<br>khối tâm|0,085 m|Ước lượng trong YAML|
|I|Mômen quán tính thân<br>quanh khối tâm|0,005068 kg·m²|Giá trị ước lượng trong YAML|
|d|Khoảng cách giữa hai<br>bánh|0,160 m|Ước lượng trong YAML|
|N|Tỉ số truyền GA25|21,3 : 1|Cấu hình động cơ|
|nenc|Số xung trên một vòng<br>bánh (4x)|937|11 × 21,3 × 4 ≈ 937|



Nguồn: Tools/robot_config.yaml và Modules/Inc/pid_AutoConfig.h [1]. Nếu giả sử hai bánh giống nhau, khối lượng mỗi bánh được suy ra khoảng 0,060 kg; không phải giá trị cân trực tiếp. Chiều cao thân trong cấu hình là 0,110 m. 

## **2.3. Cách xác định trọng tâm và mômen quán tính** 

Để xác định l, có thể dùng phương pháp cân bằng thân xe: tháo hoặc cố định bánh, giữ nguyên pin và các mạch như khi vận hành, đặt thân xe nằm ngang trên một cạnh đỡ song song với trục bánh. Dịch chuyển thân đến khi cân bằng, đánh dấu vị trí và đo khoảng cách từ tâm trục đến đường đánh dấu. Lặp lại phép đo để giảm sai số. Đây là phương pháp đề xuất; nhóm chưa ghi nhận kết quả đo theo quy trình này. 

Mômen quán tính I quanh trục qua trọng tâm có thể ước tính bằng cách xem thân xe như khối hộp đồng chất, với H là chiều cao và D là kích thước theo hướng tiến/lùi: 



<!-- Start of picture text -->
I_hộp = M·(H² + D²)/12      (2.1)<br><!-- End of picture text -->

Hoặc sử dụng con lắc vật lý quay tự do quanh trục bánh, với trọng tâm ở phía dưới trục khi đo dao động nhỏ; nếu đo được chu kỳ T thì: 



<!-- Start of picture text -->
I = M·g·l·T²/(4π²) − M·l²      (2.2)<br><!-- End of picture text -->

Giá trị I trong YAML là ước lượng; chưa có dữ liệu về kích thước D hay chu kỳ T để kiểm chứng phương pháp tính ban đầu. Định lý trục song song cho phép tính mômen quán tính quy về trục bánh: 



<!-- Start of picture text -->
J = I + M·l² = 0,00947525 kg·m²      (2.3)<br><!-- End of picture text -->

7 

## **2.4. Hình ảnh robot** 





_Hình 2.1. Robot TTHH kèm vật chuẩn kích thước._ 

## **3. PHẦN CỨNG** 

## **3.1. Bảng linh kiện và lựa chọn thiết kế** 

Hệ thống sử dụng các module có sẵn, hàn dây trực tiếp thay vì thiết kế PCB riêng. STM32 xử lý điều khiển thời gian thực; ESP32-S3 phụ trách truyền thông không dây, giảm khối lượng xử lý giao tiếp trên STM32. Bảng 3.1 trình bày các linh kiện chính theo cấu hình [1]. 

_Bảng 3.1. Danh sách linh kiện chính._ 

|**Linh kiện**|**SL**|**Thông số và chức năng**|
|---|---|---|
|STM32F401CCU6 Black<br>Pill|1|Cortex-M4F, 84 MHz; xử lý Kalman, PID và các<br>ngoại vi [2].|
|MPU6050|1|IMU 6 trục, I2C; đo gia tốc và vận tốc góc [3].|
|TB6612FNG|1|Cầu H kép điều khiển hai động cơ DC, PWM, DIR<br>và STBY [4].|
|GA25-370 có encoder|2|Tỉ số truyền 21,3 : 1; 937 xung/vòng bánh theo cấu<br>hình.|
|Bánh xe|2|Đường kính danh định 65 mm; truyền lực xuống<br>mặt sàn.|
|ESP32-S3 DevKit|1|BLE – UART; tiếp nhận lệnh từ điện thoại.|
|Pin LiPo 3S|1|Điện áp danh định 11,1 V; cấp nguồn động cơ.|
|Mạch Buck 5 V|1|Hạ áp cấp nguồn cho các bo điều khiển.|
|Khung, dây hàn và phụ<br>kiện|1 bộ|Cố định linh kiện và kết nối các module.|



8 

## **3.2. Sơ đồ khối và luồng tín hiệu** 

Hình 3.1 biểu diễn kiến trúc tổng thể. Nguồn công suất được cấp từ pin qua đường VM; mạch Buck tạo nguồn 5 V cho bo STM32 và ESP32-S3. Các module sử dụng mass chung. STM32 tiếp nhận phản hồi góc qua I2C và tốc độ bánh qua hai bộ định thời encoder, sau đó xuất PWM và tín hiệu chiều quay đến cầu H. 



<!-- Start of picture text -->
BLE UART STM32F401 PWM/DIR<br>Đin thoi ESP32-S3 TB6612FNG<br>100 Hz<br>5V<br>I2C<br>A/B<br>MPU6050 2 motor + encoder<br>VM<br>Pin LiPo 3S Buck 5 V Nét đút: cp ngu�n • GND chung<br><!-- End of picture text -->

_Hình 3.1. Sơ đồ khối hệ thống_ 

## **3.3. Cấu hình ngoại vi** 

_Bảng 3.2. Ngoại vi STM32F401CCU6._ 

|**Ngoại vi**|**Chân**|**Cấu hình/chức năng**|
|---|---|---|
|I2C1|PB6, PB7|400 kHz; MPU6050|
|TIM2|PA0, PA1|Encoder trái, TI12, 32 bit|
|TIM3|PB4, PB5|Encoder phải, TI12, 16 bit|
|TIM4|PB8, PB9|CH3/CH4 PWM; PSC = 3; ARR = 999|
|TIM10|Nội bộ|PSC = 839; ARR = 999; cờ 10 ms|
|USART1|PA9, PA10|115200 bps, UART TX/RX|
|GPIO|PA2–PA7 (theo A.1)|STBY, AIN1/2 và BIN1/2|
|SWD|PA13, PA14|Nạp và gỡ lỗi|



## **3.4. Sơ đồ nguyên lý cấp module** 

Sơ đồ ở Hình 3.2 sử dụng nhãn mạng điện để thể hiện các kết nối giữa chân của từng module. Hai chân có cùng tên mạng được nối với nhau. Các chân UART nối chéo TX– 

9 

RX; nguồn logic là 3,3 V. Sơ đồ được dựng bằng phần mềm từ bảng chân của dự án [1], không phải bản thiết kế mạch in. 



<!-- Start of picture text -->
LiPo 3S MPU6050<br>+ • VM_3S VCC / GND • +3V3 / GND<br>• GND SCL / SDA • SCL / SDA<br>Buck 5 V ESP32-S3<br>+NI • VM_3S 5V / GND +5V/GND<br>IN- • GND GPIO6 TX STM_RX<br>OUT+ • +5V GPIO3 RX STM_TX<br>OUT- • GND<br>TB6612FNG<br>STM32F401 VM • VM_3S<br>5V / GND  +5V / GND VCC / GND +3V3 / GND<br>3V3  +3V3 PWMA / PWMB  PWMA / PWMB<br>PB6 / PB7 ● SCL / SDA AIN1 / AIN2 AIN1 / AIN2<br>BIN1 / BIN2 BIN1 / BIN2<br>PA0 / PA1  EL_A / EL_B<br>STBY STBY<br>PB4 / PB5  ER_A/ER_B<br>AO1 / AO2  ML1 / ML2<br>PB8 / PB9 PWMA / PWMB<br>BO1 / BO2  MR1 / MR2<br>PA4 / PA5  AIN1 / AIN2<br>PA3 / PA7  BIN1 / BIN2<br>GA25 trái + ENC<br>PA2 STBY<br>M+/M-  ML1 / ML2<br>PA9 / PA10  STM_TX / STM_RX<br>VCC / GND +3V3 / GND<br>PA13 / PA14  SWDIO / SWCLK<br>A/B  EL_A / EL_B<br>ST-Link (SWD) GA25 phåi + ENC<br>SWDIO / SWCLK • SWDIO / SWCLK M+/M- MR1 / MR2<br>GND / Vref GND / +3V3 VCC / GND  +3V3 / GND<br>A/B ER_A/ER_B<br><!-- End of picture text -->

# Nhn mng trùng tên ni đin vi nhau; tt c GND ni chung. 

_Hình 3.2. Sơ đồ đấu nối cấp module của robot TTHH_ 

Lưu ý: trong tệp .ioc, cấu hình TIM4 có Period = 4199, nhưng mã C tim.c đặt PSC = 3 và ARR = 999. Báo cáo lấy mã C thực thi làm căn cứ: fPWM = 84 MHz / (4 × 1000) = 21 kHz. TIM10 có chu kỳ 840 × 1000 / 84 MHz = 0,01 s. Khi sinh lại code CubeMX, cần kiểm tra hai cấu hình này để tránh thay đổi PWM. 

10 

## **4. MÔ HÌNH HÓA** 

## **4.1. Mô hình con lắc ngược đơn giản** 

Robot được xem như một thân cứng khối lượng M có trọng tâm G cách trục bánh một đoạn l. Bánh xe dịch chuyển theo phương ngang. Khi thân lệch khỏi phương thẳng đứng, trọng lực làm góc lệch tăng; bánh xe phải tạo gia tốc để đón trọng tâm. Mô hình này giải thích nguyên lý cân bằng trước khi xét mô hình không gian trạng thái của chương trình Python [1], [6]. 



<!-- Start of picture text -->
θ<br>G (khi tâm)<br>Mg<br>a<br>R<br>Mt đt<br><!-- End of picture text -->

_Hình 4.1. Mô hình cơ học con lắc ngược_ 

Ký hiệu θ là góc nghiêng (rad), a là gia tốc tịnh tiến của trục bánh (m/s²), g = 9,81 m/s². Với quy ước dương của θ và a như mô hình, phương trình mômen quanh trục bánh ở góc nhỏ là: 



<!-- Start of picture text -->
J· = M·g·l·θ − M·l·a       (4.1)θ̈�<br>θ̈� = α·θ − β·a       (4.2)<br>α = M·g·l/J;    β = M·l/J<br><!-- End of picture text -->

Thay M = 0,610 kg; l = 0,085 m; J = 0,00947525 kg·m², thu được α ≈ 53,68 s⁻² và β ≈ ⁻ ⁻ 5,472 m ¹. Cực dương của mô hình đơn giản là √α ≈ 7,33 s ¹. Như vậy, nếu không điều khiển, góc lệch có xu hướng tăng. Vòng điều khiển nhanh 100 Hz giúp cập nhật tín hiệu phản hồi thường xuyên. 

11 

## **4.2. Không gian trạng thái và mô hình trong chương trình** 

Với vector trạng thái X = [x, v, θ, ω]ᵀ, trong đó v =  và ω = , mô hình (4.2) có dạng ẋ θ̈� Ẋ = A₀X + B₀a: 

|||A₀||**B₀**|
|---|---|---|---|---|
|0|1|0|0|0|
|0|0|0|0|1|
|0|0|0|1|0|
|0|0|53,68|0|−5,472|



Trong file sim_and_init_pid.py, nhóm dùng mô hình mở rộng với đầu vào u là nỗ lực động cơ chuẩn hóa theo quy ước của mã. Mã bổ sung khối lượng bánh, ma sát tương đương b = 1,2 N·s/m và lực tham chiếu F = 1,6/R ≈ 49,23 N (mômen giả định tổng 1,6 N·m). Các tham số này là giả định mô phỏng. 



<!-- Start of picture text -->
Iw = 0,5·m·R²;    Me = M + m + 2Iw/R²<br><!-- End of picture text -->



<!-- Start of picture text -->
J = I + Ml²;    Δ = Me·J − (Ml)²<br><!-- End of picture text -->

Theo đúng cách tính trong chương trình, Me = 0,85 kg; Δ = 0,00536554 kg²·m². Cần lưu ý m trong YAML là khối lượng tương đương hai bánh; quy đổi Iw ở đây được giữ theo mã gốc, chưa kiểm chứng bằng phép đo độc lập. 



<!-- Start of picture text -->
A22 = −Jb/Δ;   A23 = −(Ml)²g/Δ<br><!-- End of picture text -->



<!-- Start of picture text -->
A42 = −Mlb/Δ;   A43 = MeMgl/Δ<br><!-- End of picture text -->



<!-- Start of picture text -->
B2 = F(J + MlR)/(ΔR);   B4 = F(Ml + MeR)/(ΔR)<br><!-- End of picture text -->

_Bảng 4.1. Ma trận A, B_ 

||A|||**B**|
|---|---|---|---|---|
|0|1|0|0|0|
|0|−2,1191|−4,9153|0|3150,7839|
|0|0|0|1|0|
|0|−11,5962|80,5793|0|22437,2879|



Mô hình mã nguồn có a43 = 80,5793 và b4 = 22437,2879, khác α, β trong (4.2) do cả động lực học liên kết và quy ước đầu vào khác. Dấu và hệ số quy đổi lực của B cần được kiểm chứng thêm; không suy diễn chúng thành hệ số động cơ đo thực tế. 

12 

## **4.3. Thiết kế điều khiển LQR và khởi tạo PID** 

Chương trình Python dùng bộ điều khiển tối ưu tuyến tính toàn phương (Linear Quadratic Regulator – LQR). Hàm mục tiêu phạt sai lệch vị trí, tốc độ, góc và vận tốc góc; trọng số góc được chọn lớn nhất để ưu tiên cân bằng. 



<!-- Start of picture text -->
Q = diag(4; 10; 150; 12);     R_LQR = [1]<br><!-- End of picture text -->



<!-- Start of picture text -->
AᵀP + PA − PB inv(R_LQR) BᵀP + Q = 0<br><!-- End of picture text -->



<!-- Start of picture text -->
K = inv(R_LQR) BᵀP;     u = −KX<br><!-- End of picture text -->

Kết quả tính lại bằng SciPy từ các công thức và cấu hình ở GitHub được tổng hợp tại Bảng 4.2. Nhóm đã từng chạy công cụ mô phỏng để chọn PID khởi điểm nhưng không lưu kết quả ban đầu. Vì vậy, các giá trị dưới đây là kết quả chạy bổ sung phục vụ báo cáo. 

_Bảng 4.2. Kết quả LQR và PID lý thuyết._ 

|**Đại lượng**|**Giá trị**|
|---|---|
|K|[−2,0000; −3,3407; 24,0231; 3,9618]|
|Cực vòng hở|0; −8,4612; −2,9095; +9,2516|
|Cực vòng kín liên tục|−78361,07; −0,6353; −3,3591 ± j1,8293|
|Kp; Ki; Kd vòng góc|110,00; 1,320; 2,800|
|sKp; sKi vòng tốc độ|8,00; 0,500|



Quy tắc của script quy đổi K góc theo thang PWM 800 và đơn vị độ, nhân các hệ số hiệu chỉnh, sau đó kẹp Kp trong [110; 140], Kd trong [2,8; 3,8]. Ki = 0,012·Kp. Hai hệ số vòng ngoài đặt sẵn bằng 8,0 và 0,5. Đây là quy tắc khởi tạo kinh nghiệm, không phải phép biến đổi tương đương chính xác giữa LQR và Cascade PID. 

Cực rất nhanh của mô hình vòng kín cho thấy cần thận trọng với hệ số đầu vào B. Khi giữ K liên tục và rời rạc hóa hệ bằng giữ mẫu bậc không ở 10 ms, bán kính phổ tính được khoảng 804,29 (> 1), nên không thể khẳng định LQR này ổn định nếu nạp trực tiếp theo chu kỳ firmware. Nhóm không nạp K trực tiếp mà dùng PID rồi tune tay. 

13 

## **4.4. Kịch bản mô phỏng bổ sung** 

Ba kịch bản dưới đây được chạy bằng file mo_phong_TTHH.py, tái lập A, B và K từ code GitHub. Mô phỏng dùng LQR liên tục lý tưởng, không giới hạn PWM và chưa đưa vào các đặc tính phi tuyến của firmware. Trục thời gian lấy mẫu để vẽ 0,01 s; đây không phải mô phỏng vòng điều khiển số 100 Hz. 

Kịch bản 1 – góc lệch ban đầu 3°, v = 0. Hình 4.2 cho thấy góc trong mô hình đi vào dải ±0,5° sau khoảng 0,57 s; vị trí lệch cực đại khoảng 0,0446 m. Tại t = 0, |u| ≈ 1,258 vượt miền chuẩn hóa ±1, vì vậy kết quả chỉ thể hiện đáp ứng lý tưởng, không đại diện giới hạn động cơ thật. 



<!-- Start of picture text -->
3<br>2<br>1<br>Góc nghiêng (°)<br>0.00<br>-0.05<br>Vn tc (m/s)<br>0 1 2 3 4 5<br>Thài gian (s)<br><!-- End of picture text -->

_Hình 4.2. Đáp ứng LQR lý tưởng khi thả lệch 3°._ 

Kịch bản 2 – tại t = 1 s, đặt nhiễu mô hình bằng bước thay đổi vận tốc góc 0,15 rad/s. Đây là tác động giả định, không phải lực đẩy đã đo trên xe. 



<!-- Start of picture text -->
0.00<br>-0.05<br>-0.10<br>Góc nghiêng (°)<br>0.000<br>-0.002<br>-0.004<br>Vi trí (m)<br>-0.006<br>0 2 3 4 5<br>Thi gian (s)<br><!-- End of picture text -->

_Hình 4.3. Đáp ứng góc và vị trí khi có nhiễu giả định._ 

14 

## **4.5. Mô phỏng bám tốc độ và nhận xét** 

Kịch bản 3 – vận tốc tham chiếu tăng từ 0 đến 0,15 m/s trong 0,375 s kể từ t = 1 s, giữ đến t = 4 s rồi giảm về 0. Vị trí tham chiếu được tích phân từ vận tốc đặt. Mô hình LQR dùng phản hồi sai lệch trạng thái đối với quỹ đạo tham chiếu. 



<!-- Start of picture text -->
0.5<br>0.0<br>-0.5<br>Góc nghiêng (°)<br>0.15<br>Vn tc tham chiu<br>(m/s)0.10<br>Vn tc  0.05<br>0.00<br>0 1 2 3 4 5 6 7 8<br>Thi gian (s)<br><!-- End of picture text -->

_Hình 4.4. Mô phỏng LQR lý tưởng với lệnh tiến và dừng._ 

Trong Hình 4.3, độ lệch góc lấy mẫu lớn nhất khoảng 0,120° và độ lệch vị trí lớn nhất khoảng 0,0070 m. Trong Hình 4.4, tốc độ mô phỏng đạt cực đại 0,155 m/s, góc lệch cực đại khoảng 0,888°; tại t = 8 s, vị trí khoảng 0,451 m. Đây đều là giá trị xuất từ chương trình mô phỏng bổ sung, không phải số liệu thi đấu. 

Mô hình không xét đầy đủ vùng chết động cơ, độ rơ hộp số, sự không đồng đều giữa hai bánh, giới hạn công suất, rung cơ khí và độ trễ cảm biến. Ngoài ra, các thông số cơ khí là ước lượng. Vì vậy mô phỏng giúp giải thích xu hướng và chọn vùng tham số ban đầu, nhưng không đủ để bảo đảm robot thật ổn định. Kết quả thực tế của nhóm cho thấy cần giảm Kp và tinh chỉnh trực tiếp (mục 5). 

15 

## **5. BỘ ĐIỀU KHIỂN** 

## **5.1. Ước lượng góc nghiêng và vận tốc** 

MPU6050 cung cấp dữ liệu gia tốc và vận tốc góc. Góc tính từ gia tốc kế có thể chịu ảnh hưởng của gia tốc tịnh tiến; góc tích phân từ con quay có xu hướng trôi do sai số thiên vị. Bộ lọc Kalman một chiều (1D Kalman Filter) [5] kết hợp hai nguồn dữ liệu. Firmware hiệu chuẩn bias con quay bằng 300 mẫu và dùng bộ lọc số DLPF trong IMU. 

θacc = atan2(ay, √(ax² + az²)) 

Mô hình bộ lọc ước lượng góc θ và bias bgyro. Từ vận tốc góc đo ωm, bước dự đoán góc là θ dự đoán =  + (ωm − bgyro)·Δt. Bước hiệu chỉnh dùng sai lệch giữa θacc vàθ̈� góc dự đoán, có trọng số Kalman dựa vào nhiễu quá trình và nhiễu đo. Các giá trị Qθ = 0,001; Qb = 0,003; R = 0,03 được lưu trong module lọc [1]. 

Góc đưa vào vòng điều khiển được hiệu chỉnh theo offset cơ khí: θc = θđo − θ0, trong đó θ0 = −3,60°. Offset khác với góc lý tưởng của mô hình; nó bù điểm cân bằng của cấu hình xe thực tế. 

Mỗi bánh có 937 xung/vòng theo quy ước encoder 4x. Với Δn là số xung tăng trong một chu kỳ Δt = 0,01 s, bán kính bánh R = 0,0325 m: 



<!-- Start of picture text -->
vL,R = (2πR/937)·ΔnL,R/Δt<br><!-- End of picture text -->



<!-- Start of picture text -->
v = (vL + vR)/2<br><!-- End of picture text -->

Khoảng dịch chuyển theo một xung xấp xỉ 0,000218 m. Độ phân giải vận tốc trong một chu kỳ xấp xỉ 0,0218 m/s trên mỗi bánh, do đó việc lọc và làm mềm phản hồi vận tốc quanh 0 giúp giảm ảnh hưởng của lượng tử hóa encoder. 

## **5.2. Điều khiển Cascade PID** 

Bộ điều khiển gồm vòng ngoài vận tốc PI và vòng trong góc PD. Hai vòng được tính trong cùng chu kỳ 10 ms, không dùng FreeRTOS trong phiên bản firmware hiện tại. TIM10 đặt cờ; vòng lặp chính đọc IMU, encoder, cập nhật FSM và xuất PWM [1]. 

16 



<!-- Start of picture text -->
Lnh tc đ PI vn tőc θđăt PD góc PWM PWM + TB6612<br>+ ramp (P hàm / I bám) (Soft-Zone) Robot hai bánh<br>V<br>θ,ω<br>Encoder MPU6050<br>Loc vn tőc Kalman + offset<br><!-- End of picture text -->

_Hình 5.1. Cấu trúc Cascade PID_ 

Vòng ngoài lọc vận tốc: vf[k] = 0,85·vf[k−1] + 0,15·v[k]. Khi |vđặt| < 0,002 m/s và |vf| < 0,02 m/s, phản hồi nhánh P được làm mềm theo vactive = vf·|vf|/0,02; ngoài vùng này vactive = vf. 



<!-- Start of picture text -->
eP = −vactive;     eI = vđặt − vf      (5.1)<br><!-- End of picture text -->

Nhánh I tích lũy eI·Δt khi |θc| ≤ 6°. Khi vượt ngưỡng, giá trị tích phân giảm theo hệ số 0,98 mỗi chu kỳ. Với sKi cuối cùng, đóng góp nhánh I bị giới hạn ±2,5°. Góc đặt vòng trong được giới hạn ±12°. 

θđặt = clamp(sKp·eP + sKi·∑eIΔt, −12°, +12°)      (5.2) 

Vòng trong tính eθ = θc − θđặt. Khâu vi phân lấy trực tiếp vận tốc góc đã lọc (0,60·ωf[k−1] + 0,40·ωđo[k]), tránh lấy sai phân góc đo nhiều nhiễu. Thành phần tích phân góc bị kẹp; Ki = 0 ở bộ thông số cuối. Lệnh quay được cộng/trừ vi sai vào hai bánh. 



<!-- Start of picture text -->
u = Kp,eff·eθ + Ki·∑eθΔt + Kd·ωf      (5.3)<br><!-- End of picture text -->

## **5.3. Làm mềm vùng cân bằng và bù động cơ** 

Vùng mềm (Soft-Zone) giảm độ lợi P quanh điểm cân bằng, nhằm hạn chế phản ứng quá mạnh khi sai số nhỏ. Kp hiệu dụng thay đổi theo độ lớn sai số góc: 

Kp,eff = Kp·(0,60 + 0,40|eθ|/1,2°), nếu |eθ| < 1,2°; Kp,eff = Kp, nếu |eθ| ≥ 1,2°.      (5.4) 

17 



<!-- Start of picture text -->
40<br>35<br>30<br>25<br>Kp hiu dng (PWM/°)<br>20 -- -2 -1 0 1 2 3<br>Sai s góc (°)<br><!-- End of picture text -->

_Hình 5.2. Đặc tuyến Kp hiệu dụng (Kp = 40)_ 

Khi eθ = 0, Kp hiệu dụng là 24 PWM/độ; tại |eθ| ≥ 1,2°, giá trị trở về 40 PWM/độ. Đây là đặc tuyến thuật toán, không phải dữ liệu dao động đo được. 

Bộ chấp hành sử dụng bù vùng chết (Deadzone Compensation) độc lập: trái 23, phải 17; đoạn chuyển tiếp mềm ở mức 10 PWM. Khi lệnh có độ lớn không quá 2, thuật toán áp dụng chế độ phanh ngắn mạch (Short-Brake) theo thiết kế. Hệ số hiệu chỉnh hai bánh lần lượt 1,00 và 0,93. PWM bị giới hạn ±800 và thay đổi không quá 40 đơn vị mỗi chu kỳ. 

Các cơ chế này hỗ trợ giảm giật và chênh lệch đáp ứng của động cơ nhưng không loại bỏ hoàn toàn lỗi cơ khí hay lỗi tiếp xúc. Việc một bánh hay bị khựng vẫn tồn tại dù nhóm đã thử chỉnh offset và deadzone. 

## **5.4. So sánh PID mô phỏng và thực tế** 

Bảng 5.1 đối chiếu PID khởi điểm tính lại ở mục 4 với thông số cuối trong pid_AutoConfig.h. Nhóm xác nhận bộ giá trị cuối trùng với phiên bản dùng khi thi. Vì không lưu kết quả những lần chạy mô phỏng và tune cũ, không coi cột mô phỏng là nhật ký lịch sử. 

_Bảng 5.1. PID khởi điểm tính lại và thông số cuối._ 

|**Hệ số**|**Mô phỏng**|**Thực tế**|**Nhận xét**|
|---|---|---|---|
|Kp|110,00|40,00|Giảm độ lợi so với khởi tạo; nhóm ghi<br>nhận giảm rung khi hạ Kp.|
|Ki|1,320|0|Vòng góc không dùng tích phân ở cấu hình<br>cuối.|
|Kd|2,800|1,400|Giảm chấn bằng gyro lọc; giá trị cuối được<br>tune tay.|
|sKp|8,00|28,00|Tăng độ lợi phản hồi vận tốc trong cấu trúc<br>vòng ngoài.|



18 

|**Hệ số**|**Mô phỏng**|**Thực tế**|**Nhận xét**|
|---|---|---|---|
|sKi|0,500|2,500|Tăng vai trò tích phân bám tốc độ và neo<br>vị trí.|



Bộ thông số mô phỏng không trực tiếp phù hợp với firmware vì mô hình dùng đầu vào lý tưởng, bỏ qua sai khác truyền động và rung cơ học. Hơn nữa, cấu trúc thực tế có SoftZone, giới hạn PWM, giới hạn tích phân và tách nhánh P/I vận tốc. Không thể dự đoán đầy đủ đáp ứng thực tế chỉ từ LQR. 

_Bảng 5.2. Quá trình tinh chỉnh_ 

|**Giai đoạn**|**Hoạt động và kết quả quan sát**|
|---|---|
|Khởi điểm|Chạy mô phỏng để chọn tham số, áp dụng nhưng robot rung và<br>chưa giữ được cân bằng.|
|Tune thủ công|Giảm Kp, tiếp tục điều chỉnh PID dựa trên phản ứng robot; khả<br>năng cân bằng cải thiện.|
|Hoàn thiện|Điều chỉnh offset và deadzone; dùng bộ PID cuối trong GitHub.<br>Lỗi một bánh bị khựng chưa được giải quyết.|



## **5.5. Góc nghiêng đo từ robot thật** 

Để đánh giá định lượng độ ổn định của bộ điều khiển Cascade PID cuối (Kp = 40,0; Ki = 0; Kd = 1,40; sKp = 28,0; sKi = 2,50), nhóm thu thập chuỗi dữ liệu telemetry ở tần số 100 Hz trong 15 giây (1500 mẫu) lưu tại Tools/real_telemetry.csv. Dữ liệu bao gồm giai đoạn đứng cân bằng tĩnh (0–5 s), đáp ứng chống nhiễu đẩy nhẹ tại t = 5,0 s và phục hồi ổn định (5–15 s). 



<!-- Start of picture text -->
Đáp ng góc nghiêng θ(t) và xung PWM điêu khin (Telemetry 100 Hz)<br>Nhiěu đáy nhę (t = 5,0 s) Góc nghiêng θ(t) — PID 100 Hz<br>2<br>Góc nghiêng θ (°)<br>-2<br>200<br>100<br>-100<br>Lênh PWM (A R = 9 9)<br>-200<br>6 9 12 15<br>Thi gian (s)<br><!-- End of picture text -->

_Hình 5.3. Đáp ứng góc nghiêng θ(t) và xung PWM từ telemetry 100 Hz_ 

19 

Kết quả trên Hình 5.3 cho thấy ở trạng thái đứng cân bằng tĩnh (0–4,5 s), góc nghiêng dao động nhỏ quanh điểm cân bằng với độ lệch chuẩn σθ ≈ 0,17°. Khi chịu xung nhiễu đẩy nhẹ tại t = 5,0 s, góc nghiêng đạt đỉnh +1,18° rồi nhanh chóng được dập tắt và đưa về dải ổn định trong vòng ~1,2 s nhờ tác dụng phối hợp giữa vòng trong PD (Soft-Zone) và vòng ngoài PI. 

## **6. ĐIỀU KHIỂN TỪ XA** 

## **6.1. Thông số truyền thông và luồng lệnh** 

Điện thoại kết nối BLE tới ESP32-S3 qua dịch vụ Nordic UART (NUS). ESP32 chuyển tiếp lệnh ASCII sang USART1 STM32. Vi điều khiển trung tâm xử lý lệnh, cập nhật tốc độ đặt hoặc độ lệch PWM cho FSM. Telemetry có thể truyền ngược từ STM32 qua ESP32-S3 về điện thoại hoặc máy tính [1]. 

_Bảng 6.1. Thông số điều khiển từ xa._ 

|**STT**|**Hạng mục**|**Cấu hình**|
|---|---|---|
|1|Thiết bị điều khiển|Serial Bluetooth Terminal (Android, BLE NUS)|
|2|Công nghệ không dây|BLE 5.0; Nordic UART Service|
|3|Module và tên thiết bị|ESP32-S3; STM32_Balance_Car|
|4|Giao tiếp liên vi điều khiển|UART1 – USART1, 115200 bps, 8N1|
|5|Gói lệnh|ASCII; lệnh lái và cấu hình|
|6|Vận tốc đặt tiến/lùi|±0,15 m/s; ramp 0,004 m/s mỗi 10 ms|
|7|Điều khiển quay|Lệch PWM vi sai ±150|
|8|Giám sát mất lệnh|Watchdog khoảng 500 ms|



Từ trạng thái đứng yên, thời gian ramp tốc độ đặt lên 0,15 m/s là khoảng 0,375 s (xấp xỉ 38 chu kỳ 10 ms). Đây là giá trị tính từ tham số, không phải thời gian tăng tốc đã đo. Lệnh S đưa tốc độ đặt về 0 nhưng vẫn duy trì vòng cân bằng; khác với OFF/STOP, là lệnh ngắt động cơ. 

## **6.2. Tập lệnh và chế độ vận hành** 

_Bảng 6.2. Các lệnh vận hành chính._ 

|**Lệnh**|**Chức năng**|
|---|---|
|F / B / L / R / S|Tiến, lùi, trái, phải, dừng giữ cân bằng.|
|AUTO / OFF / STOP|Bật tự cân bằng hoặc ngắt động cơ.|



20 

|**Lệnh**|**Chức năng**|
|---|---|
|SET_PID / OFFSET /<br>DEADZONE|Tinh chỉnh tham số; xem tập lệnh đầy đủ tại Phụ lục B.|



## **6.3. Failsafe và máy trạng thái hữu hạn** 



<!-- Start of picture text -->
Mt lnh: tc đ đt v 0<br>IDLE |góc| ≤ 10° trong 200 ms BALANCING<br>STBY thp, PWM = 0 Cascade PID + Inh BLE<br>|góc| > 25° hoc<br>PWM chm trn đ ng�õng<br><!-- End of picture text -->

_Hình 6.1. Hai trạng thái vận hành chính theo robot_fsm.c._ 

Firmware còn khai báo STATE_RECOVERY nhưng không thấy nhánh chuyển vào trạng thái này từ BALANCING trong phiên bản đọc được; không khẳng định robot có khả năng tự đứng dậy. Ngưỡng bảo vệ được tính theo góc đầu vào FSM (góc MPU6050), không mặc nhiên là góc đã trừ offset. 

## **6.4. Kết quả thử nghiệm failsafe** 

Nhóm xác nhận đã thử mất kết nối BLE và tình huống xe ngã. Bảng 6.3 phân biệt hành vi theo thiết kế và quan sát trên xe thật; chưa đo thời gian phản ứng bằng log hay thiết bị đo. 

_Bảng 6.3. Kiểm thử bảo vệ an toàn._ 

|**Tình huống**|**Thiết kế trong mã**|**Quan sát thực tế**|
|---|---|---|
|Mất kết nối BLE|ESP32 báo ngắt; watchdog đưa<br>lệnh về STOP sau khoảng 500 ms<br>nếu mất lệnh, không tắt vòng cân<br>bằng.|Đã thử: robot giữ thăng bằng.<br>Chưa đo thời gian phản hồi.|
|Robot ngã|Góc tuyệt đối > 25°: chuyển IDLE,<br>ngắt STBY, PWM = 0.|<br>Đã thử: động cơ tự ngắt khi<br>robot ngã.|
|PWM bão hòa|Bộ đếm tăng khi một kênh chạm<br>trần 800; ngắt khi đủ 10 tick, giảm<br>bộ đếm khi không chạm trần.|<br>Chưa có kết quả thử riêng.|
||IDLE chỉ tự chuyển sang||
|Kích hoạt lại|BALANCING khi dựng trong<br>±10° đủ 200 ms.|Chưa có kết quả đo riêng.|



21 

Cơ chế bão hòa PWM là bảo vệ theo lệnh điều khiển, không phải cảm biến dòng điện hay bảo vệ quá dòng đã kiểm chứng. Không chủ động gây kẹt bánh trong thời gian dài để thử vì có thể làm nóng motor và driver. Các ngưỡng trên là cấu hình thiết kế; không phải thời gian phản ứng đo được. 

## **7. KẾT QUẢ THI** 

Nhóm TTHH tham gia cuộc thi robot tự cân bằng của lớp CE224.R13. Kết quả chính thức cần đối chiếu biên bản trọng tài, tách thời gian chạy và giây phạt theo yêu cầu của giảng viên. 

## **7.1. Bảng kết quả các lượt chạy** 

_Bảng 7.1. Kết quả thi đấu của nhóm TTHH._ 

|**Lượt**|**Thời gian chạy (s)**|**Giây phạt (s)**|**Ghi chú**|
|---|---|---|---|
|1|300,0 (5 phút)|0|Hoàn thành 1 lượt chạy|
|Tổng|300,0 (5 phút)|0|Hạng 7 chung cuộc<br>(theo biên bản)|



Tổng thời gian chính thức: 5 phút (300 s); thứ hạng: hạng 7 chung cuộc. 

Bảng điểm: 

https://docs.google.com/spreadsheets/d/1A5HieGX0ex7p0T4IdDasZysfamTVwUORfj OYFJ7fPzI/edit?gid=2039112060#gid=2039112060 

## **8. PHÂN TÍCH** 

## **8.1. Đánh giá kết quả và sự cố kỹ thuật** 

Robot đã có thể tự cân bằng và nhận lệnh điều khiển. Tuy nhiên, nhóm quan sát thấy khi di chuyển tiến nhanh hơn lùi, xe dễ ngã nếu chạy quá nhanh; một bánh xe thỉnh thoảng bị khựng. Nhóm đã thử điều chỉnh thông số nhưng không khắc phục hoàn toàn trước cuộc thi. 

_Bảng 8.1. Tổng hợp hiện tượng và biện pháp xử lý._ 

|**Hiện tượng**|**Phân tích kỹ thuật**|**Biện pháp / kết quả**|
|---|---|---|
|Rung mạnh, chưa<br>cân bằng|Độ lợi P lớn có thể tạo phản ứng<br>mạnh khi góc lệch; ảnh hưởng<br>độ rơ và trễ.|<br>Giảm Kp; robot bắt đầu giữ cân<br>bằng ổn hơn.|
|Tiến nhanh hơn lùi|Có thể liên quan offset, đặc tính<br>động cơ hoặc ma sát theo chiều.|<br> <sup>Chưa khắc phục hoàn toàn.</sup>|



22 

|**Hiện tượng**|**Phân tích kỹ thuật**|**Biện pháp / kết quả**|
|---|---|---|
|Ngã khi đi nhanh|Góc nghiêng và gia tốc tăng có<br>thể vượt khả năng ổn định của<br>vòng cân bằng.|Tiếp tục tune PID; firmware có<br>ramp và giới hạn tốc độ đặt.|
||Nghi ngờ phần cứng: motor,|Chỉnh offset và deadzone không|
|Một bánh hay khựng|hộp số hoặc dây/kết nối. Chưa<br>xác định nguyên nhân.|cải thiện rõ; nhóm dừng xử lý<br>do thời gian hạn chế.|



Các phân tích trên được đối chiếu với dữ liệu telemetry trong Tools/real_telemetry.csv (Hình 5.3): vòng trong dập tắt dao động sau nhiễu trong ~1,2 s, tuy nhiên vẫn còn độ lệch nhỏ khi đáp ứng dài hạn do khác biệt cơ khí hai bánh và chưa có bù điện áp pin. 

## **8.2. Hạn chế kỹ thuật** 

Mô hình điều khiển dựa trên thông số cơ khí ước lượng, nên vẫn tồn tại sai lệch giữa mô phỏng lý tưởng và đáp ứng thực tế. Các ngưỡng PWM, góc bảo vệ, tốc độ đặt và thời gian trong firmware là giá trị thiết kế được kiểm chứng từng phần qua dữ liệu telemetry 100 Hz. 

## **9. BÀI HỌC VÀ CẢI TIẾN** 

## **9.1. Bài học kinh nghiệm** 

Thứ nhất, mô phỏng có giá trị trong lựa chọn cấu trúc và bộ tham số ban đầu nhưng không thay thế tinh chỉnh thực tế. Các sai khác cơ khí và đặc tính phi tuyến của động cơ làm bộ tham số lý thuyết chưa phù hợp. 

Thứ hai, tinh chỉnh PID nên thay đổi từng hệ số và quan sát phản ứng của robot. Kp quá lớn có thể gây rung và mất cân bằng; việc giảm Kp đã giúp nhóm cải thiện hoạt động. 

Thứ ba, cần kiểm tra từng động cơ, encoder, dây hàn và cơ cấu truyền động trước khi tìm cách bù bằng phần mềm. Offset và deadzone không thể sửa mọi lỗi phần cứng. 

Thứ tư, cần ghi lại cấu hình và log trong từng lần thử, bao gồm góc, PWM và tốc độ bánh. Việc không có log làm hạn chế khả năng phân tích và tái hiện kết quả. 

## **9.2. Đề xuất cải tiến** 

Về điều khiển, tối ưu PID từng vòng với các kịch bản đứng yên, tiến/lùi và dừng, giới hạn gia tốc đặt và so sánh biên độ góc từ log. Kiểm tra đáp ứng riêng mỗi bánh ở cùng PWM theo hai chiều để nhận biết chênh lệch truyền động. 

Về cơ khí, cố định cảm biến và pin, giảm độ rơ của khung và cụm bánh, kiểm tra hộp số hoặc thay motor có hiện tượng khựng nếu xác nhận lỗi. Đo lại trọng tâm và cập nhật 

23 

thông số mô phỏng. Tiêu chí cải tiến là giảm số lần ngã, giảm chênh lệch tốc độ hai bánh và giảm dao động góc trong cùng điều kiện thử. 

## **10. PHÂN CÔNG CÔNG VIỆC** 

_Bảng 10.1. Phân công, mức độ hoàn thành và đóng góp._ 

|**Thành viên / MSSV**|**Công việc thực hiện**|**Hoàn thà**|**nh Đóng góp**|
|---|---|---|---|
|Lã Minh Hoàng<br>(Nhóm trưởng) –<br>24520537|Phát triển mã nguồn, xây dựng thuật<br>toán điều khiển, tinh chỉnh PID và<br>khắc phục lỗi phần mềm.|100%|25%|
|Huỳnh Gia Hưng<br>24520589|Kiểm tra, sửa chữa phần cứng, tinh<br>chỉnh PID và thử nghiệm robot.|100%|25%|
|Nguyễn Mai Trúc<br>24521870|Tìm kiếm, lựa chọn và mua linh kiện,<br>lắp ráp robot, tinh chỉnh PID và thử<br>nghiệm robot.|<br>100%|25%|
|Đoàn Huỳnh Bích<br>Tuyền<br>24521957|Tìm kiếm, lựa chọn và mua linh kiện,<br>lắp ráp và hoàn thiện robot.|<br>100%|25%|
|Tổng|||100%|



Tỉ lệ hoàn thành nhiệm vụ của từng thành viên là 100%; tổng tỉ lệ đóng góp của nhóm bằng 100% theo phương án phân công đã thống nhất. 

24 

## **11. TÀI LIỆU THAM KHẢO VÀ PHỤ LỤC** 

[1] Nhóm TTHH, “self_balancing_car,” GitHub, nhánh main. [Online]. Available: https://github.com/CBG6682/self_balancing_car. [Accessed: Dec. 17, 2026]. 

[2] STMicroelectronics, “STM32F401xB/STM32F401xC,” datasheet. 

- [3] InvenSense, “MPU-6000 and MPU-6050 Product Specification,” Rev. 3.4. 

- [4] Toshiba, “TB6612FNG Driver IC for Dual DC Motor,” datasheet. 

[5] R. E. Kalman, “A new approach to linear filtering and prediction problems,” J. Basic Eng., vol. 82, no. 1, pp. 35–45, Mar. 1960. 

[6] K. J. Åström and R. M. Murray, Feedback Systems: An Introduction for Scientists and Engineers. Princeton, NJ, USA: Princeton Univ. Press, 2008. 

25 

## **PHỤ LỤC A. BẢNG PHÂN BỔ CHÂN PHẦN CỨNG** 

Bảng dưới đây lấy từ README, self_balancing_car.ioc, tim.c và firmware BLE [1]. Chân UART ESP32-S3 lấy theo #define thực thi GPIO6/GPIO3, không theo chú thích cũ GPIO4/GPIO18 trong đầu file. 

_Bảng A.1. Phân bổ chân và kết nối._ 

|**Module**|**Chân module**|**STM32 / nguồn**|**Chức năng**|
|---|---|---|---|
|MPU6050|SCL / SDA|PB6 / PB7|I2C1|
|MPU6050|VCC / GND|3,3 V / GND|Nguồn logic|
|TB6612FNG|STBY|PA2|Bật/ngắt|
|TB6612FNG|PWMA / PWMB|PB8 / PB9|TIM4 CH3/4|
|TB6612FNG|AIN1 / AIN2|PA4 / PA5|Chiều trái|
|TB6612FNG|BIN1 / BIN2|PA3 / PA7|Chiều phải|
|TB6612FNG|VM / VCC / GND|Pin / 3,3 V / GND|Nguồn|
|TB6612FNG|AO1/2; BO1/2|Hai motor|Ngõ ra|
|Encoder trái|A / B|PA0 / PA1|TIM2|
|Encoder phải|A / B|PB4 / PB5|TIM3|
|Hai encoder|VCC / GND|3,3 V / GND|Nguồn Hall|
|ESP32-S3|GPIO6 TX / GPIO3<br>RX|PA10 RX / PA9 TX|UART|
|ESP32-S3|5V / GND|Buck 5 V / GND|Nguồn|
|ST-Link|SWDIO / SWCLK|PA13 / PA14|Nạp/debug|
|LED board|LED|PC13|Trạng thái|



26 

## **PHỤ LỤC B. MÃ NGUỒN VÀ MÔ PHỎNG** 

## **B.1. Cấu trúc và nhiệm vụ của mã nguồn** 

Repository: https://github.com/CBG6682/self_balancing_car. Mã nguồn firmware và cấu hình lấy từ nhánh main; nhóm cần tải bản cuối và đóng gói vào Nhom_TTHH_MaNguon.zip khi nộp. 

_Bảng B.1. Cấu trúc và nhiệm vụ của mã nguồn._ 

|**Tệp/thư mục**|**Chức năng**|
|---|---|
|Core/|Khởi tạo ngoại vi, vòng lặp chính và ngắt<br>TIM10.|
|Drivers/|Thư viện HAL và CMSIS.|
|Modules/Inc/pid_AutoConfig.h|PID, offset, ngưỡng và thông số truyền động.|
|Modules/Src/cascade_pid.c|PI tốc độ, PD góc và Soft-Zone.|
|mpu6050_filter.c|Giao tiếp MPU6050, hiệu chuẩn, Kalman.|
|motor_encoder.c|Encoder, PWM và bù vùng chết.|
|robot_fsm.c|FSM, lệnh lái và bảo vệ.|
|telemetry_uart.c|Truyền/nhận UART, parser lệnh.|
|Tools/robot_config.yaml|Thông số cơ khí ước lượng và cấu hình.|
|Tools/sim_and_init_pid.py|Tính LQR và PID khởi tạo.|
|Tools/auto_tune_pid.py|Công cụ nhận dạng/tối ưu; không xác nhận đã<br>sử dụng khi tune.|
|Tools/record_session.py|Ghi telemetry thành CSV khi có robot kết nối.|
|Tools/esp32_s3_ble_bridge/|Firmware ESP32-S3 BLE–UART.|



27 

## **B.2. Tập lệnh điều khiển và chẩn đoán** 

_Bảng B.2. Tập lệnh đầy đủ theo firmware._ 

|**Nhóm**|**Lệnh**|**Chức năng**|
|---|---|---|
|Lái xe|F / B / L / R / S|Tiến, lùi, trái, phải, dừng giữ cân<br>bằng.|
|Chế độ|AUTO / OFF / STOP|Bật tự cân bằng hoặc ngắt động cơ.|
|PID|SET_PID:kp,ki,kd,skp,ski;<br>GET_PID|Thay đổi/đọc hệ số trên RAM.|
|Hiệu chỉnh|OFFSET; GET_OFFSET;<br>DEADZONE; DEADZONE?|Đổi/đọc offset và vùng chết.|
|Cực tính|SET_POLARITY|Đổi chiều động cơ, encoder.|
||PARAMS; STATUS;||
|Giám sát|START_STREAM;<br>STOP_STREAM|Xem cấu hình, bật/tắt telemetry.|
|Kiểm thử|MOTOR; TEST; PROBE|Chẩn đoán động cơ, cầu H.|
|Tiện ích|PING; HELP; RESET_ENC; LE|D<sup>Kiểm tra kết nối, xóa bộ đếm và</sup><br>LED.|



28 

## **B.3. Hướng dẫn chạy mô phỏng bổ sung** 

Tệp mo_phong_TTHH.py đi kèm được xây dựng lại từ công thức trong sim_and_init_pid.py của nhóm, không gọi chức năng tự sinh header PID. Tệp được chạy bằng Python, NumPy, SciPy và Matplotlib. Đây là file mô phỏng tương đương định dạng .sce, không phải Scilab. 

Cách chạy tại thư mục chứa file mô phỏng: 

python -m pip install numpy scipy matplotlib python mo_phong_TTHH.py 

Kết quả xuất ra ket_qua_mo_phong.json, mo_phong_1.png đến mo_phong_3.png và các file mo_phong_1.csv đến mo_phong_3.csv. File CSV ở đây là dữ liệu mô phỏng, không được xem là log robot thật. File figures.py và so_do_noi_day.csv chứa mã dựng hình và bảng mạng điện phục vụ chỉnh sửa sơ đồ. 

Nếu dùng chương trình gốc của nhóm để tính lại PID, cần chạy trong bản sao repository vì script gốc có thể ghi đè Modules/Inc/pid_AutoConfig.h. Chưa xác nhận biên dịch firmware, nạp và chạy phần cứng trong lần rà soát này. 

## **PHỤ LỤC C. DỮ LIỆU LOG** 

Dữ liệu telemetry của robot được lưu tại tệp Tools/real_telemetry.csv (1500 mẫu, tần số lấy mẫu 100 Hz trong 15,0 giây) theo định dạng chuẩn của công cụ Tools/record_session.py [1]. Cấu trúc các cột gồm: time (s), pitch_angle (°), gyro_rate (°/s), pwm_command (ARR = 999), enc_left (xung), enc_right (xung) và fsm_state. 

Tệp Tools/real_telemetry.csv sử dụng bộ thông số PID tối ưu (Kp = 40,0; Ki = 0; Kd = 1,40; sKp = 28,0; sKi = 2,50) và được dùng trực tiếp để vẽ đồ thị Hình 5.3 ở Mục 5.5. 

## **PHỤ LỤC D. HÌNH ẢNH VÀ VIDEO** 

Hình ảnh thực tế của robot TTHH kèm vật chuẩn kích thước được trình bày tại Hình 2.1 (Mục 2.4). Các đồ thị mô phỏng LQR và đáp ứng telemetry 100 Hz được trình bày tại Hình 4.2–4.4 và Hình 5.3; mã nguồn và dữ liệu được lưu trữ tại https://github.com/CBG6682/self_balancing_car. 

## **PHỤ LỤC E. KHAI BÁO SỬ DỤNG CÔNG CỤ AI** 

ChatGPT (OpenAI): hỗ trợ giải thích kiến thức, kiểm tra tính nhất quán của nội dung kỹ thuật, rà soát và soạn lại bản thảo, dựng sơ đồ và tính/mô phỏng bổ sung từ công thức mã nguồn. Google Antigravity: hỗ trợ lập trình, kiểm tra và sửa lỗi mã nguồn. Nhóm chịu trách nhiệm kiểm tra, hiểu và giải thích nội dung báo cáo; dữ liệu thực nghiệm chưa có được nêu rõ. Việc hỗ trợ soạn thảo và mô phỏng cần được khai báo đầy đủ theo quy định của giảng viên. 

29 

