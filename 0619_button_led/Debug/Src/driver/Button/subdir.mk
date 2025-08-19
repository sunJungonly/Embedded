################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Src/driver/Button/Button.c 

OBJS += \
./Src/driver/Button/Button.o 

C_DEPS += \
./Src/driver/Button/Button.d 


# Each subdirectory must supply rules for building sources it contributes
Src/driver/Button/%.o Src/driver/Button/%.su Src/driver/Button/%.cyclo: ../Src/driver/Button/%.c Src/driver/Button/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DNUCLEO_F411RE -DSTM32 -DSTM32F4 -DSTM32F411RETx -c -I../Inc -I"D:/STM32CubeIDE/0619_button_led/Src/driver/GPIO" -I"D:/STM32CubeIDE/0619_button_led/Src/driver/LedBar" -I"D:/STM32CubeIDE/0619_button_led/Src/driver/SystemClock" -I"D:/STM32CubeIDE/0619_button_led/Src/ap" -I"D:/STM32CubeIDE/0619_button_led/Src/driver/Button" -I"D:/STM32CubeIDE/0619_button_led/Src/driver/FND" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Src-2f-driver-2f-Button

clean-Src-2f-driver-2f-Button:
	-$(RM) ./Src/driver/Button/Button.cyclo ./Src/driver/Button/Button.d ./Src/driver/Button/Button.o ./Src/driver/Button/Button.su

.PHONY: clean-Src-2f-driver-2f-Button

