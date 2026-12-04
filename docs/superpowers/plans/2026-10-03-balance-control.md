# Balance Control Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Implement a safe two-wheel balancing controller using LoRa commands, ICM20948, TIM3/TIM4 encoders, and TIM2 PWM for TB6612FNG.

**Architecture:** Keep LoRa framing and parser API, replace only the payload schema. The 1 ms main task runs a speed-to-angle encoder PID followed by an IMU angle PID, mixes steering into independent motor PWM outputs, and forces outputs off on invalid commands, link loss, disable, or excessive tilt. LoRa RX and telemetry tasks follow the existing `mainDrone.c` RTOS pattern.

**Tech Stack:** STM32F411 HAL, CMSIS-RTOS v1 / FreeRTOS, existing `PID.c`, existing ICM20948 driver and LoRa UART Receive-to-Idle DMA.

**Spec:** `docs/superpowers/specs/2026-10-03-balance-control-design.md`

## Global Constraints

- Keep LoRa framing header, length, and CRC unchanged; replace only `LoRaData` fields.
- Use TIM2 CH1/CH2 on PA0/PA1 for motor PWM.
- Use PB12/PB13/PB14/PB15 for AIN1/AIN2/BIN1/BIN2; keep IMU CS on PB0; configure PA8 as STBY output.
- The controller loop period is 1 ms; telemetry period is 50 ms; link timeout uses `LINK_TIMEOUT`. Keep the configured TIM2 PWM period at 4999 and use the timer autoreload value to clamp duty.
- Add only short comments at the beginning of new functions when needed; no inline explanatory comments.
- Keep PID and encoder conversion values as explicit initial tunable values; do not claim hardware tuning is complete.

## Review Focus

- A truncated or malformed UART frame must not be copied into `LoRaPayload` or refresh link time; test parser length/header/CRC validation.
- Encoder counters crossing 0/65535 must produce signed pulse delta; test both wrap directions.
- Zero/invalid `dt` or non-finite sensor/control values must not result in nonzero PWM; test fail-safe output.
- LoRa link timeout and disabled state must set both PWM channels to zero and STBY low; test common stop path.
- Motor reversal and steering signs depend on wiring; make direction GPIO mapping and signs easy to adjust and verify at low output with wheels raised.

---

### Task 1: LoRa balancing payload and frame validation

**Files:**
- Modify: `Core/Inc/LoRa.h`
- Modify: `Core/Src/LoRa.c`

**Interfaces:**
- `LoRaData` is the packed command frame: `header1`, `header2`, `length`, `int16_t speed`, `int16_t steer`, `uint8_t motorEnable`, `checksum`.
- `LoRaTelemetry_t` is a separate packed frame with its own header and fields for left/right PWM, enable, pitch, left/right RPM, and checksum.
- Keep `LoRa_Data_t`, `LoRa_Init`, `LoRa_Reset`, `LoRa_ReceiveData`, and `CRC8Calculate`; change `LoRa_Handle` to accept the actual received byte count.
- Command length remains `sizeof(LoRaData) - 4`; CRC covers preceding frame bytes as currently defined.

- [ ] **Step 1: Replace drone payload fields and reset defaults**

Use a packed command payload of `int16_t speed`, `int16_t steer`, `uint8_t motorEnable`, and checksum; retain fixed header/length framing. Define a separate packed telemetry payload with left/right PWM, pitch, left/right RPM, enable and checksum so command fields are never reused as unrelated telemetry. Initialize command fields and enable to zero.

- [ ] **Step 2: Validate frame bounds before copy**

Update `LoRa_Handle` to inspect only bytes up to actual receive `Size`, reject wrong header, expected length, invalid motorEnable, CRC mismatch, or incomplete payload, and update `lastRxTime` only for an accepted full frame. Preserve a compatibility wrapper if needed by existing callers; pass received byte count to a new helper only if the caller provides it reliably.

- [ ] **Step 3: Run firmware build and verify frame size calculations**

Expected: the firmware compiles; malformed frames do not change payload/link timestamp. Confirm command and telemetry frame lengths, CRC positions, and radio receive capacity match their packed types.

### Task 2: Encoder sampling, PID setup, and motor output

**Files:**
- Modify: `Core/Src/main.c`
- Modify: `Core/Inc/main.h` only if a control constant is needed.

**Interfaces:**
- `Encoder_Update(Encoder_Data_t *enc, TIM_HandleTypeDef *timer, float dt_sec)` updates signed `delta_pulses`, `total_pulses`, and RPM for the supplied encoder timer. Extract `Encoder_Delta(uint16_t previous, uint16_t current)` as the pure wrap-safe counter helper; test normal increments/decrements and both 16-bit wrap directions in a temporary assert executable compiled with host `cc` if available.
- `Motor_Set(int16_t left, int16_t right)` applies direction GPIO and TIM2 PWM compares.
- `Motor_Stop(void)` clears both PWM outputs and direction/STBY safely.
- Main controller globals use independent PID objects for wheel speed and body angle.

- [ ] **Step 1: Add an assert-based encoder delta check**

Create a temporary host C file including the exact pure `Encoder_Delta(uint16_t previous, uint16_t current)` implementation and assertions for normal positive/negative deltas plus wrap cases `65535→0 == 1` and `0→65535 == -1`. Compile with the discovered host C compiler, run it to observe failure of the pre-fix arithmetic, then update the implementation and rerun successfully. Do not add a test framework or permanent test target.

- [ ] **Step 2: Update encoder state for both timer handles**

Read TIM3 and TIM4 counters separately, retain previous counters as unsigned 16-bit values, derive signed 16-bit delta by modular subtraction, and calculate RPM only for finite positive `dt_sec`. Preserve the existing encoder PPR constant as an initial value and make left/right inversion explicit.

- [ ] **Step 3: Initialize control PID objects and start PWM**

Initialize two speed PID objects and one angle PID object with conservative initial gains, output limits and integral limits. Start TIM2 CH1/CH2 with initial compare zero. Do not reuse drone roll/pitch PIDs; this robot balances around one axis.

- [ ] **Step 4: Implement motor output through TB6612 GPIO and TIM2**

Map PB12/PB13 to motor A direction and PB14/PB15 to motor B direction. Configure PA8 as STBY GPIO output, initialize it low, and drive it high only when output is enabled. Use sign for direction, absolute value for PWM compare clamped to `__HAL_TIM_GET_AUTORELOAD(&htim2)` (configured period 4999). Map left/right motor to CH1/CH2 consistently.

- [ ] **Step 5: Run encoder check and firmware build**

Expected: assert check passes, project compiles, and output compare remains in timer ARR bounds.

### Task 3: RTOS tasks, LoRa receive recovery, control loop and telemetry

**Files:**
- Modify: `Core/Src/main.c`
- Modify: `Core/Inc/main.h` only if task periods require a value correction.

**Interfaces:**
- `MainFnc` uses `MAIN_PERIOD` to read IMU/encoders, calculate speed-to-angle target then angle PID, and set both motors.
- `LoRaRecFnc` calls `LoRa_Handle` and updates link from valid receive timestamps.
- `LoRaTrnFnc` sends packed telemetry at `LORA_TRANSMIT_PERIOD`.
- HAL UART callbacks act only on USART6, rearm Receive-to-Idle DMA, and never perform telemetry transmission from RX callback.

- [ ] **Step 1: Implement 1 ms MainFnc using drone task pattern**

Use `vTaskDelayUntil` with `pdMS_TO_TICKS(MAIN_PERIOD * 1000)`, matching `mainDrone.c`. On every loop update IMU angle, both encoders, validate `E22.link`, `motorEnable`, finite values and tilt limit. Calculate average wheel speed; speed PID output becomes bounded angle setpoint; angle PID output becomes common motor effort; steer adds/subtracts bounded effort. Stop and reset PIDs on any unsafe state.

- [ ] **Step 2: Implement LoRaRecFnc and UART callbacks**

Re-arm UART Receive-to-Idle DMA at initialization and after each receive/error callback. In the receive event callback, ensure `huart == &huart6`, pass `Size` to frame handling through a size-aware interface, and avoid transmit work in interrupt context. The task updates `E22.link` from `lastRxTime` and writes status LED.

- [ ] **Step 3: Implement LoRaTrnFnc telemetry**

Use the separate packed telemetry payload defined in Task 1. Include left/right PWM, motorEnable, pitch and left/right RPM. Set sync header, payload length, checksum, and call `LoRa_TransmitData` at 50 ms cadence. Use a telemetry header distinct from the command header so the handheld parser can distinguish direction.

- [ ] **Step 4: Implement DebugFnc minimally**

Retain periodic task shape; add one concise status print only if needed for tuning. Never block or print at the 1 ms control rate.

- [ ] **Step 5: Run checks and full firmware build**

Expected: parser, encoder and mixer checks pass; firmware build succeeds; invalid frames do not refresh link; motor output is zero on disable, link loss, tilt fault, invalid `dt`, or non-finite input.

### Task 4: Final integration review

**Files:**
- Review changes in: `Core/Inc/LoRa.h`, `Core/Src/LoRa.c`, `Core/Src/main.c`, `Core/Inc/main.h`.

- [ ] **Step 1: Check structure sizes, length, CRC and telemetry direction**

Confirm command and telemetry packet definitions and the handheld firmware agree on every field and frame size. Verify telemetry uses a distinct header and does not reinterpret command fields.

- [ ] **Step 2: Check CubeMX pin and generated initialization consistency**

Confirm PA0/PA1 TIM2 PWM, PB4/PB5 TIM3 encoder, PB6/PB7 TIM4 encoder, PB0 IMU CS, PB12–PB15 direction, and PA8 STBY match `XeCanBang.ioc` and generated MSP initialization.

- [ ] **Step 3: Complete verification and report hardware assumptions**

Run the firmware build and all available assert checks. Report that motor polarity, encoder polarity/PPR, safe tilt limit, and PID gains still require wheels-raised hardware tuning.
