################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

-include ../makefile.init

RM := rm -rf

# All of the sources participating in the build are defined here
-include sources.mk
-include Drivers/STM32H7xx_HAL_Driver/Src/subdir.mk
-include Core/Startup/subdir.mk
-include Core/Src/subdir.mk
-include Core/Lib/ili9341/subdir.mk
-include Core/Lib/OV7670/subdir.mk
-include objects.mk

ifneq ($(MAKECMDGOALS),clean)
ifneq ($(strip $(S_DEPS)),)
-include $(S_DEPS)
endif
ifneq ($(strip $(S_UPPER_DEPS)),)
-include $(S_UPPER_DEPS)
endif
ifneq ($(strip $(C_DEPS)),)
-include $(C_DEPS)
endif
endif

-include ../makefile.defs

OPTIONAL_TOOL_DEPS := \
$(wildcard ../makefile.defs) \
$(wildcard ../makefile.init) \
$(wildcard ../makefile.targets) \


BUILD_ARTIFACT_NAME := 0709_ILI9341_TFT_LCD_OV7670_DCMI
BUILD_ARTIFACT_EXTENSION := elf
BUILD_ARTIFACT_PREFIX :=
BUILD_ARTIFACT := $(BUILD_ARTIFACT_PREFIX)$(BUILD_ARTIFACT_NAME)$(if $(BUILD_ARTIFACT_EXTENSION),.$(BUILD_ARTIFACT_EXTENSION),)

# Add inputs and outputs from these tool invocations to the build variables 
EXECUTABLES += \
0709_ILI9341_TFT_LCD_OV7670_DCMI.elf \

MAP_FILES += \
0709_ILI9341_TFT_LCD_OV7670_DCMI.map \

SIZE_OUTPUT += \
default.size.stdout \

OBJDUMP_LIST += \
0709_ILI9341_TFT_LCD_OV7670_DCMI.list \


# All Target
all: main-build

# Main-build Target
main-build: 0709_ILI9341_TFT_LCD_OV7670_DCMI.elf secondary-outputs

# Tool invocations
0709_ILI9341_TFT_LCD_OV7670_DCMI.elf 0709_ILI9341_TFT_LCD_OV7670_DCMI.map: $(OBJS) $(USER_OBJS) D:\STM32CubeIDE\0709_ILI9341_TFT_LCD_OV7670_DCMI\STM32H743XIHX_FLASH.ld makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-gcc -o "0709_ILI9341_TFT_LCD_OV7670_DCMI.elf" @"objects.list" $(USER_OBJS) $(LIBS) -mcpu=cortex-m7 -T"D:\STM32CubeIDE\0709_ILI9341_TFT_LCD_OV7670_DCMI\STM32H743XIHX_FLASH.ld" --specs=nosys.specs -Wl,-Map="0709_ILI9341_TFT_LCD_OV7670_DCMI.map" -Wl,--gc-sections -static --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -Wl,--start-group -lc -lm -Wl,--end-group
	@echo 'Finished building target: $@'
	@echo ' '

default.size.stdout: $(EXECUTABLES) makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-size  $(EXECUTABLES)
	@echo 'Finished building: $@'
	@echo ' '

0709_ILI9341_TFT_LCD_OV7670_DCMI.list: $(EXECUTABLES) makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-objdump -h -S $(EXECUTABLES) > "0709_ILI9341_TFT_LCD_OV7670_DCMI.list"
	@echo 'Finished building: $@'
	@echo ' '

# Other Targets
clean:
	-$(RM) 0709_ILI9341_TFT_LCD_OV7670_DCMI.elf 0709_ILI9341_TFT_LCD_OV7670_DCMI.list 0709_ILI9341_TFT_LCD_OV7670_DCMI.map default.size.stdout
	-@echo ' '

secondary-outputs: $(SIZE_OUTPUT) $(OBJDUMP_LIST)

fail-specified-linker-script-missing:
	@echo 'Error: Cannot find the specified linker script. Check the linker settings in the build configuration.'
	@exit 2

warn-no-linker-script-specified:
	@echo 'Warning: No linker script specified. Check the linker settings in the build configuration.'

.PHONY: all clean dependents main-build fail-specified-linker-script-missing warn-no-linker-script-specified

-include ../makefile.targets
