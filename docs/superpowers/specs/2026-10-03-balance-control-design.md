# Thiết kế vòng điều khiển xe cân bằng hai bánh

## Mục tiêu

Hoàn thiện firmware hiện tại để xe nhận lệnh từ bộ điều khiển qua LoRa, dùng ICM20948 và hai encoder để giữ thăng bằng và điều khiển tiến/lùi, rẽ. Tái sử dụng cách chia task và truyền nhận LoRa đang có trong `mainDrone.c`, nhưng giữ riêng phần phần cứng và đầu ra phù hợp xe hai bánh.

## Ràng buộc đã thống nhất

- Không thay đổi framing LoRa: header, length và CRC giữ nguyên; chỉ thay nội dung `LoRaData`.
- Payload lệnh gồm tốc độ tiến/lùi, rẽ và enable. Giá trị lệnh có giới hạn và được xác thực trước khi dùng.
- Điều khiển cascade: encoder PID điều chỉnh góc đặt theo sai số tốc độ; PID IMU điều khiển công suất cân bằng. Tín hiệu rẽ tạo vi sai công suất trái/phải.
- TIM2 CH1/CH2 (PA0/PA1 theo `.ioc`) xuất PWM hai motor.
- TB6612FNG: AIN1/AIN2/BIN1/BIN2 lần lượt PB12/PB13/PB14/PB15 theo pinout người dùng đã chọn; STBY tạm gán PA8, cần nối STBY tới chân này và giữ LOW khi khởi động, HIGH khi motor được enable.
- IMU CS giữ PB0 theo cấu hình hiện tại; encoder TIM3/TIM4 giữ PB4/PB5 và PB6/PB7.
- Thông số PID, encoder và hệ số đổi tốc độ/góc là giá trị khởi đầu có thể hiệu chỉnh trên xe.
- Comment mới chỉ ghi ngắn ở đầu hàm khi cần giải thích; không thêm comment nội dòng.

## Kiến trúc và luồng dữ liệu

1. Khởi tạo TIM2 PWM, TIM3/TIM4 encoder, IMU, LoRa và PID trước khi khởi động scheduler.
2. `MainFnc` chạy theo chu kỳ 1 ms: lấy mẫu IMU, cập nhật encoder trái/phải, kiểm tra lệnh/link và trạng thái an toàn, tính PID tốc độ cho góc đặt, tính PID góc IMU cho công suất nền, trộn lệnh rẽ thành PWM trái/phải, rồi cập nhật TIM2.
3. `LoRaRecFnc` gọi `LoRa_Handle`, cập nhật trạng thái link từ thời điểm nhận hợp lệ và LED/trạng thái enable. UART Receive-to-Idle callback chỉ lọc UART LoRa, cập nhật dữ liệu nhận theo parser hiện có và khởi động lại nhận DMA; callback lỗi khởi động lại nhận.
4. `LoRaTrnFnc` tạo gói telemetry theo pattern `mainDrone.c`, gồm công suất motor, trạng thái enable, góc IMU và tốc độ encoder, rồi gửi theo chu kỳ đã cấu hình.
5. `DebugFnc` là task debug theo chu kỳ; không in liên tục ở tốc độ vòng điều khiển.

## An toàn và lỗi

- PWM bằng 0 và reset trạng thái PID khi disable, mất link quá `LINK_TIMEOUT`, payload sai/ngoài miền hoặc góc nghiêng vượt ngưỡng.
- Không áp dụng payload lỗi CRC/length; chỉ cập nhật thời điểm link sau gói hợp lệ.
- Callback UART chỉ xử lý `huart6`, dùng `Size` để giới hạn phần dữ liệu nhận hợp lệ; không phát telemetry phản hồi ngay trong callback nhận.
- Encoder delta xử lý wrap-around timer và chu kỳ dt không hợp lệ; tốc độ không được tính khi dt bằng 0.
- Mỗi output PID/PWM bị giới hạn miền trước khi xuất phần cứng.

## Phạm vi file

- `Core/Inc/LoRa.h`: thay các trường payload drone bằng lệnh/telemetry xe cân bằng; giữ struct wrapper và framing.
- `Core/Src/LoRa.c`: reset payload mặc định an toàn; bảo đảm parser chỉ nhận gói đủ kích thước hợp lệ trước khi copy và cập nhật link.
- `Core/Src/main.c`: khởi tạo PID/PWM/encoder, bổ sung cập nhật hai encoder và điều khiển motor, triển khai các RTOS task theo pattern `mainDrone.c`, sửa UART callbacks.
- `Core/Inc/main.h`: chỉ chỉnh chu kỳ/giới hạn điều khiển nếu cần.
- Thêm một kiểm tra nhỏ có thể chạy cho parser/payload nếu build native khả thi; nếu không, xác minh bằng build firmware hiện có.

## Xác minh

- Build cấu hình firmware hiện tại.
- Kiểm tra tĩnh rằng kích thước payload, trường length, CRC length và callback DMA dùng thống nhất sau khi đổi struct.
- Kiểm tra rằng mất LoRa link/disable/góc nghiêng quá giới hạn đều đưa TIM2 CH1/CH2 về 0.
- Kiểm tra encoder trái đọc TIM3 và encoder phải đọc TIM4, với wrap-around signed delta.
- Thử nghiệm thực tế ban đầu ở bánh treo khỏi mặt đất; hiệu chỉnh chiều motor, dấu encoder/IMU, ngưỡng nghiêng và gain PID trước khi đặt xe xuống nền.

## Ngoài phạm vi

- Không thay đổi pin map CubeMX trong đợt triển khai firmware; PB12–PB15 đã do người dùng gán làm chân chiều, PB0 giữ cho IMU CS. PA8 là giả định STBY; nếu STBY nối nguồn mức HIGH cố định thì có thể bỏ điều khiển chân này.
- Không tự suy đoán thông số encoder, đường kính bánh, vận tốc vật lý hoặc tuning PID chuẩn.
- Không thêm cảm biến, bộ lọc mới hoặc giao thức cấu hình PID qua LoRa.
