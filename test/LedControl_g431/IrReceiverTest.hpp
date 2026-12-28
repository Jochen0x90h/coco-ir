#pragma once

#include <coco/platform/Loop_TIM2.hpp>
#include <coco/platform/IrReceiver_TIM.hpp>
#include <coco/board/config.hpp>



using namespace coco;


/// @brief Drivers for IrReceiverTest on LedControl_g431 board.
///
struct Drivers {
    Loop_TIM2 loop{APB1_TIMER_CLOCK};

    using IrReceiver = IrReceiver_TIM;
    IrReceiver ir{loop,
        // TIM3
        timer::TIM3_INFO,
        gpio::PC6 | gpio::AF2, // data pin TIM3_CH1
        1, // channel 1

        nvic::Priority::MEDIUM,
        APB1_TIMER_CLOCK}; // TIM3, TIM5
    IrReceiver::Buffer<80> buffer1{ir};
    IrReceiver::Buffer<80> buffer2{ir};
};

Drivers drivers;

extern "C" {
void TIM3_IRQHandler() {
    drivers.ir.TIM_IRQHandler();
}
}
