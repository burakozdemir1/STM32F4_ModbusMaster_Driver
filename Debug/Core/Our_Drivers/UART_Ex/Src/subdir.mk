################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Our_Drivers/UART_Ex/Src/ring_buffer.c \
../Core/Our_Drivers/UART_Ex/Src/uart.qrbcom.c \
../Core/Our_Drivers/UART_Ex/Src/uart_ex.c 

OBJS += \
./Core/Our_Drivers/UART_Ex/Src/ring_buffer.o \
./Core/Our_Drivers/UART_Ex/Src/uart.qrbcom.o \
./Core/Our_Drivers/UART_Ex/Src/uart_ex.o 

C_DEPS += \
./Core/Our_Drivers/UART_Ex/Src/ring_buffer.d \
./Core/Our_Drivers/UART_Ex/Src/uart.qrbcom.d \
./Core/Our_Drivers/UART_Ex/Src/uart_ex.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Our_Drivers/UART_Ex/Src/%.o Core/Our_Drivers/UART_Ex/Src/%.su Core/Our_Drivers/UART_Ex/Src/%.cyclo: ../Core/Our_Drivers/UART_Ex/Src/%.c Core/Our_Drivers/UART_Ex/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F446xx -c -I../Core/Inc -I"C:/denemeler2/MasterModbus_STM32F4/Core/Our_Drivers/Modbus_Ex/Inc" -I"C:/denemeler2/MasterModbus_STM32F4/Core/Our_Drivers/Timer_Ex/Inc" -I"C:/denemeler2/MasterModbus_STM32F4/Core/Our_Drivers/UART_Ex/Inc" -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Our_Drivers-2f-UART_Ex-2f-Src

clean-Core-2f-Our_Drivers-2f-UART_Ex-2f-Src:
	-$(RM) ./Core/Our_Drivers/UART_Ex/Src/ring_buffer.cyclo ./Core/Our_Drivers/UART_Ex/Src/ring_buffer.d ./Core/Our_Drivers/UART_Ex/Src/ring_buffer.o ./Core/Our_Drivers/UART_Ex/Src/ring_buffer.su ./Core/Our_Drivers/UART_Ex/Src/uart.qrbcom.cyclo ./Core/Our_Drivers/UART_Ex/Src/uart.qrbcom.d ./Core/Our_Drivers/UART_Ex/Src/uart.qrbcom.o ./Core/Our_Drivers/UART_Ex/Src/uart.qrbcom.su ./Core/Our_Drivers/UART_Ex/Src/uart_ex.cyclo ./Core/Our_Drivers/UART_Ex/Src/uart_ex.d ./Core/Our_Drivers/UART_Ex/Src/uart_ex.o ./Core/Our_Drivers/UART_Ex/Src/uart_ex.su

.PHONY: clean-Core-2f-Our_Drivers-2f-UART_Ex-2f-Src

