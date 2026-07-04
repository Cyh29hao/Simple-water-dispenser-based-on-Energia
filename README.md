# Simple Water Dispenser Based on Energia / 基于 Energia 的简易饮水机状态机

<p align="center">
  <strong>Energia sketch for a three-state water-dispenser simulator with child-lock, dispensing, and LED state feedback.</strong><br />
  PUSH1/PUSH2 input · RED/GREEN LED output · TimerA interrupt polling · public coursework archive
</p>

<p align="center">
  <a href="#中文">中文</a>
  ·
  <a href="#english">English</a>
  ·
  <a href="https://github.com/Cyh29hao/Simple-water-dispenser-based-on-Energia">Repository</a>
</p>

<p align="center">
  <img alt="Version" src="https://img.shields.io/badge/Version-1.0.0-47d6ff" />
  <img alt="Stack" src="https://img.shields.io/badge/Stack-Energia%20%7C%20C%2FC%2B%2B%20%7C%20TimerA-0f172a" />
  <img alt="Target" src="https://img.shields.io/badge/Target-TI%20LaunchPad%20style%20board-2563eb" />
  <img alt="License" src="https://img.shields.io/badge/License-MIT-7c3aed" />
</p>

> Snapshot: 2026-07-05, UTC+8. This README is based on the local Energia experiment source selected for public release. Course reports and task sheets are intentionally excluded from this repository.

## Project Map

```mermaid
flowchart LR
    User["User buttons<br/>PUSH1 / PUSH2"] --> ISR["TimerA ISR<br/>20 ms polling"]
    ISR --> Logic["transition_flag<br/>forward / retreat"]
    Logic --> Loop["Energia loop<br/>state update"]
    Loop --> LED["RED_LED / GREEN_LED<br/>lock and water status"]
    Loop --> State["3-state dispenser FSM"]
```

```mermaid
stateDiagram-v2
    [*] --> Locked
    Locked: State 0\nLocked\nRED on, GREEN off
    Unlocked: State 1\nUnlocked idle\nRED off, GREEN off
    Dispensing: State 2\nWater dispensing\nRED off, GREEN on
    Locked --> Unlocked: hold child-lock button for 3 s
    Unlocked --> Locked: no water request for 3 s
    Unlocked --> Dispensing: press and release water button
    Dispensing --> Locked: press and release water button
```

## Quick Facts

| Item | Current state |
| --- | --- |
| Project type | Energia embedded-state-machine sketch |
| Main sketch | `SimpleWaterDispenser/SimpleWaterDispenser.ino` |
| Inputs | `PUSH1` as child-lock button, `PUSH2` as water button |
| Outputs | `RED_LED` for locked state, `GREEN_LED` for dispensing state |
| Timing | TimerA helper, 20 ms interrupt period, 3 s long-press / timeout thresholds |
| Included diagrams | Flowchart and state-machine diagrams under `docs/` |
| License | MIT |

<a id="中文"></a>

<details open>
<summary><strong>中文说明</strong></summary>

## 项目定位

这是一个基于 Energia 的简易饮水机功能模拟项目。它不驱动真实水泵，而是用 LaunchPad 风格开发板上的两个按键和两个 LED 模拟“童锁 / 解锁 / 放水”三种状态，重点展示有限状态机、按键边沿检测、定时器中断轮询和状态输出。

## 当前进展

仓库整理为可直接打开的 Energia sketch：

- `SimpleWaterDispenser.ino`：饮水机状态机主逻辑。
- `Timer.cpp` / `Timer.h`：基于 TimerA 的 1-20 ms 周期中断工具，本项目设置为 20 ms。
- `docs/`：流程图和状态机图，来自本地实验材料中的公开安全部分。

## 功能说明

| 状态 | LED 表现 | 进入 / 退出逻辑 |
| --- | --- | --- |
| 状态 0：锁定 | 红灯亮，绿灯灭 | 默认状态；长按童锁键约 3 秒后解锁 |
| 状态 1：解锁待机 | 红灯灭，绿灯灭 | 解锁后进入；3 秒内没有放水请求则自动退回锁定 |
| 状态 2：放水 | 红灯灭，绿灯亮 | 解锁后按下并释放放水键进入；再次按下并释放放水键后停止并锁定 |

实现上，中断服务程序负责读取当前状态下需要检测的按键、维护前进/后退计时器，并通过 `volatile int transfer_flag` 把状态转移信号交给主循环。主循环只负责输出 LED 状态、消费状态转移标志并重置相关计时变量。

## 技术结构

```text
SimpleWaterDispenser/
├─ SimpleWaterDispenser.ino   # FSM, button logic, LED output
├─ Timer.cpp                  # TimerA setup and interrupt vector
└─ Timer.h                    # Timer helper declaration
```

关键实现点：

- `button_checked[current_state]` 根据状态选择本轮需要观察的按键。
- `state_value[current_state][2]` 把状态映射到红/绿 LED 输出。
- `f_timing` / `r_timing` 分别处理正向状态转移和解锁后的 3 秒回退。
- `SetTimer(isrTimer, 20)` 让按键检测以固定周期执行，减少主循环阻塞。

## 本地运行

1. 安装 Energia，并选择与 `PUSH1`、`PUSH2`、`RED_LED`、`GREEN_LED` 常量兼容的 TI LaunchPad 风格开发板。
2. 打开 `SimpleWaterDispenser/SimpleWaterDispenser.ino`。
3. 确认 `Timer.cpp` 和 `Timer.h` 与 `.ino` 文件在同一个 sketch 目录。
4. 选择串口和开发板后上传。
5. 用 `PUSH1` 模拟童锁键，用 `PUSH2` 模拟放水键，观察红/绿 LED 状态变化。

## 边界与注意事项

- 本仓库是功能模拟，不包含继电器、水泵、电磁阀或真实饮水机硬件驱动。
- `Timer.cpp` 中的计数配置假设当前 Energia/板卡时钟与课程实验环境一致；如果换板或换时钟，需要重新核对 `TA1CCR0 = timerPeriod_ms * 3125L`。
- 本次公开只保留源码、图示和必要说明，不包含课程任务书、实验报告等非运行必需材料。

## 下一步路线

- 增加串口调试输出，方便记录状态转移。
- 抽出更通用的按钮去抖/长按检测工具。
- 如需接入真实执行器，补充安全隔离、驱动电路和故障保护设计。

## 开源协议

MIT License. See `LICENSE`.

</details>

<a id="english"></a>

<details>
<summary><strong>English</strong></summary>

## What This Is

This is an Energia-based finite-state-machine prototype for a simple water-dispenser simulator. It uses two LaunchPad-style buttons and two LEDs to model child lock, unlocked idle, and dispensing states.

## Current Feature Set

- Three states: locked, unlocked idle, and dispensing.
- Child-lock long press detection with an approximately 3-second threshold.
- Auto-lock timeout after unlocking when no dispensing request arrives.
- Water-button press/release transitions for starting and stopping dispensing.
- TimerA-based 20 ms polling through a small `Timer` helper.

## Repository Layout

```text
SimpleWaterDispenser/
├─ SimpleWaterDispenser.ino
├─ Timer.cpp
└─ Timer.h
docs/
├─ water-dispenser-flowchart.drawio
├─ water-dispenser-flowchart.png
├─ water-dispenser-state-machine.drawio
└─ water-dispenser-state-machine.png
```

## Run Locally

Open `SimpleWaterDispenser/SimpleWaterDispenser.ino` in Energia, select a compatible TI LaunchPad-style board and serial port, then upload the sketch. The project expects `PUSH1`, `PUSH2`, `RED_LED`, and `GREEN_LED` board constants to be available.

## Boundaries

This is a simulator and public coursework archive. It does not include real pump/valve hardware control, production safety circuitry, or the original course reports.

## License

MIT License. See `LICENSE`.

</details>
