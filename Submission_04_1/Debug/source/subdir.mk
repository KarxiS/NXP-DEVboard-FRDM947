################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../source/MCXN947_Project.c \
../source/semihost_hardfault.c 

C_DEPS += \
./source/MCXN947_Project.d \
./source/semihost_hardfault.d 

OBJS += \
./source/MCXN947_Project.o \
./source/semihost_hardfault.o 


# Each subdirectory must supply rules for building sources it contributes
source/%.o: ../source/%.c source/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: MCU C Compiler'
	arm-none-eabi-gcc -D__REDLIB__ -DCPU_MCXN947VDF -DCPU_MCXN947VDF_cm33 -DCPU_MCXN947VDF_cm33_core0 -DSDK_OS_BAREMETAL -DSERIAL_PORT_TYPE_UART=1 -DSDK_DEBUGCONSOLE=1 -DCR_INTEGER_PRINTF -DPRINTF_FLOAT_ENABLE=0 -D__MCUXPRESSO -D__USE_CMSIS -DDEBUG -I"K:\pv198_du4\xsugar\drivers" -I"K:\pv198_du4\xsugar\device" -I"K:\pv198_du4\xsugar\utilities\debug_console" -I"K:\pv198_du4\xsugar\component\uart" -I"K:\pv198_du4\xsugar\utilities\debug_console\config" -I"K:\pv198_du4\xsugar\component\serial_manager" -I"K:\pv198_du4\xsugar\component\lists" -I"K:\pv198_du4\xsugar\device\periph" -I"K:\pv198_du4\xsugar\utilities" -I"K:\pv198_du4\xsugar\CMSIS" -I"K:\pv198_du4\xsugar\CMSIS\m-profile" -I"K:\pv198_du4\xsugar\utilities\str" -I"K:\pv198_du4\xsugar\board" -I"K:\pv198_du4\xsugar\source" -O0 -fno-common -g3 -gdwarf-4 -Wall -c -ffunction-sections -fdata-sections -fno-builtin -fmerge-constants -fmacro-prefix-map="$(<D)/"= -mcpu=cortex-m33 -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -D__REDLIB__ -fstack-usage -specs=redlib.specs -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.o)" -MT"$(@:%.o=%.d)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-source

clean-source:
	-$(RM) ./source/MCXN947_Project.d ./source/MCXN947_Project.o ./source/semihost_hardfault.d ./source/semihost_hardfault.o

.PHONY: clean-source

