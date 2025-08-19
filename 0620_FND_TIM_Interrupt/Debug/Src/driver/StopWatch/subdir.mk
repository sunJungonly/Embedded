################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Src/driver/StopWatch/StopWatch.c 

OBJS += \
./Src/driver/StopWatch/StopWatch.o 

C_DEPS += \
./Src/driver/StopWatch/StopWatch.d 


# Each subdirectory must supply rules for building sources it contributes
Src/driver/StopWatch/%.o Src/driver/StopWatch/%.su Src/driver/StopWatch/%.cyclo: ../Src/driver/StopWatch/%.c Src/driver/StopWatch/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DSTM32F411xE -DSTM32 -DSTM32F4 -DSTM32F411RETx -c -I../Inc -I"D:/STM32CubeIDE/0620_FND_TIM_Interrupt/Src/ap" -I"D:/STM32CubeIDE/0620_FND_TIM_Interrupt/Src/driver/Button" -I"D:/STM32CubeIDE/0620_FND_TIM_Interrupt/Src/driver/FND" -I"D:/STM32CubeIDE/0620_FND_TIM_Interrupt/Src/driver/GPIO" -I"D:/STM32CubeIDE/0620_FND_TIM_Interrupt/Src/driver/LedBar" -I"D:/STM32CubeIDE/0620_FND_TIM_Interrupt/Src/driver/SystemClock" -I"D:/STM32CubeIDE/0620_FND_TIM_Interrupt/Src/driver/TIM" -I"D:/STM32CubeIDE/0620_FND_TIM_Interrupt/Src/driver/SysTick" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Src-2f-driver-2f-StopWatch

clean-Src-2f-driver-2f-StopWatch:
	-$(RM) ./Src/driver/StopWatch/StopWatch.cyclo ./Src/driver/StopWatch/StopWatch.d ./Src/driver/StopWatch/StopWatch.o ./Src/driver/StopWatch/StopWatch.su

.PHONY: clean-Src-2f-driver-2f-StopWatch

