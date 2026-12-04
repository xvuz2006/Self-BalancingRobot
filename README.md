# XeCanBang

Firmware cho xe tự cân bằng hai bánh, sử dụng **STM32F411CEU6**, STM32 HAL và FreeRTOS.

- Đọc góc nghiêng từ ICM20948 qua SPI; xử lý dữ liệu cảm biến bằng bộ lọc VQF và bộ lọc thông thấp.
- Ổn định góc và điều khiển tốc độ hai bánh bằng PID, kết hợp encoder để đo tốc độ.
- Nhận lệnh điều khiển và gửi telemetry qua LoRa E22.
- Điều khiển hai động cơ DC bằng PWM và driver TB6612FNG.

## Sơ đồ chân kết nối

Các chân dưới đây là **chân phía STM32**, theo cấu hình [XeCanBang.ioc](XeCanBang.ioc) và mã khởi tạo ngoại vi.

| Thiết bị | Giao tiếp | Chân STM32 → chân thiết bị |
|---|---|---|
| ICM20948 | SPI1 | PA5 → SCK, PA6 → MISO, PA7 → MOSI, PB0 → CS |
| TB6612FNG — động cơ trái | TIM2 CH1, PWM | PA0 → PWMA, PB12 → AIN1, PB13 → AIN2, AO1/AO2 → động cơ trái |
| TB6612FNG — động cơ phải | TIM2 CH2, PWM | PA1 → PWMB, PB14 → BIN1, PB15 → BIN2, BO1/BO2 → động cơ phải |
| TB6612FNG | GPIO | PA8 → STBY |
| Encoder bánh trái | TIM3 encoder | PB4 → A, PB5 → B |
| Encoder bánh phải | TIM4 encoder | PB6 → A, PB7 → B |
| LoRa E22 | USART6, 115200 baud | PA11 (TX) → RXD, PA12 (RX) → TXD |
| Cổng debug | USART1, 115200 baud | PA9 (TX) → RX bộ USB–UART, PA10 (RX) → TX bộ USB–UART |
| LED trạng thái | GPIO | PC13 |
| ST-Link | SWD | PA13 → SWDIO, PA14 → SWCLK, GND → GND |

**Lưu ý khi đấu nối:**

- Nối chung GND giữa STM32, ICM20948, LoRa E22 và TB6612FNG; tín hiệu điều khiển phía STM32 dùng mức logic 3,3 V.
- Cấp nguồn logic cho TB6612FNG tại VCC và nguồn động cơ phù hợp với động cơ tại VM; không cấp nguồn động cơ từ chân nguồn STM32.
- Nối UART chéo TX–RX. Đấu đúng các chân STBY, PWM và chiều AIN/BIN; kiểm tra chiều quay từng bánh trước khi thử cân bằng.
- Giữ xe/khung chắc chắn và kê bánh khỏi mặt đất khi kiểm tra kết nối, chiều quay và PID. Đặt xe đứng yên khi khởi động để cảm biến ổn định.
- Đưa lệnh tốc độ và lái về trung tâm trước khi bật motor enable. Firmware giữ STBY ở mức thấp khi motor bị disable hoặc hệ thống disarm.
- Khi mất liên kết, nhận frame không hợp lệ hoặc góc nghiêng vượt 50°, firmware đưa lệnh tốc độ và lái về 0; **không xem đây là bảo đảm ngắt driver**. Tắt motor enable hoặc ngắt nguồn động cơ nếu cần dừng khẩn cấp.
- Định dạng gói điều khiển LoRa được khai báo trong [lora.h](Core/Inc/lora_inc/lora.h); cấu hình chân và chu kỳ điều khiển nằm trong [main.h](Core/Inc/main.h) và [XeCanBang.ioc](XeCanBang.ioc).

## Build và nạp firmware

Cần **CMake ≥ 3.22**, **Ninja**, bộ công cụ **GNU Arm Embedded (`arm-none-eabi`)** trong PATH và **ST-Link** để nạp qua SWD.

Chạy tại thư mục dự án:

```powershell
cmake --preset Debug
cmake --build --preset Debug
```

File đầu ra nằm trong `build/Debug/`: `XeCanBang.elf`, `XeCanBang.hex`, `XeCanBang.bin`. Dùng **STM32CubeProgrammer** kết nối ST-Link/SWD để nạp file `.hex`.

## Trước khi chạy thử

- Kê bánh khỏi mặt đất hoặc cố định chắc xe trước khi cấp nguồn cho động cơ.
- Kiểm tra nguồn, GND chung, trạng thái STBY và chiều quay hai động cơ; thử riêng từng bánh ở mức PWM thấp.
- Đặt xe đứng yên khi khởi động để cảm biến ổn định; đưa lệnh tốc độ/lái về trung tâm trước khi bật motor enable.
- Kiểm tra gói lệnh LoRa và telemetry theo cấu trúc trong [lora.h](Core/Inc/lora_inc/lora.h). Thử các tình huống mất liên kết và nghiêng xe khi bánh vẫn được kê khỏi mặt đất; không chỉ dựa vào bảo vệ phần mềm.
