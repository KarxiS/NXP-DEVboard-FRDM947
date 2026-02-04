################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../source/bmp280.c \
../source/cv6_du.c \
../source/semihost_hardfault.c 

C_DEPS += \
./source/bmp280.d \
./source/cv6_du.d \
./source/semihost_hardfault.d 

OBJS += \
./source/bmp280.o \
./source/cv6_du.o \
./source/semihost_hardfault.o 


# Each subdirectory must supply rules for building sources it contributes
source/%.o: ../source/%.c source/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: MCU C Compiler'
	arm-none-eabi-gcc -D__REDLIB__ -DCPU_MCXN947VDF -DCPU_MCXN947VDF_cm33 -DCPU_MCXN947VDF_cm33_core0 -DSDK_OS_BAREMETAL -DSERIAL_PORT_TYPE_UART=1 -DSDK_DEBUGCONSOLE=1 -DCR_INTEGER_PRINTF -DPRINTF_FLOAT_ENABLE=0 -D__MCUXPRESSO -D__USE_CMSIS -DDEBUG -I"C:\Users\xsugar\Documents\MCUXpressoIDE_25.6.136\workspace\cv6_du\board" -I"C:\Users\xsugar\Documents\MCUXpressoIDE_25.6.136\workspace\cv6_du\source" -I"C:\Users\xsugar\Documents\MCUXpressoIDE_25.6.136\workspace\cv6_du\drivers" -I"C:\Users\xsugar\Documents\MCUXpressoIDE_25.6.136\workspace\cv6_du\device" -I"C:\Users\xsugar\Documents\MCUXpressoIDE_25.6.136\workspace\cv6_du\utilities\debug_console" -I"C:\Users\xsugar\Documents\MCUXpressoIDE_25.6.136\workspace\cv6_du\component\uart" -I"C:\Users\xsugar\Documents\MCUXpressoIDE_25.6.136\workspace\cv6_du\utilities\debug_console\config" -I"C:\Users\xsugar\Documents\MCUXpressoIDE_25.6.136\workspace\cv6_du\component\serial_manager" -I"C:\Users\xsugar\Documents\MCUXpressoIDE_25.6.136\workspace\cv6_du\component\lists" -I"C:\Users\xsugar\Documents\MCUXpressoIDE_25.6.136\workspace\cv6_du\device\periph" -I"C:\Users\xsugar\Documents\MCUXpressoIDE_25.6.136\workspace\cv6_du\utilities" -I"C:\Users\xsugar\Documents\MCUXpressoIDE_25.6.136\workspace\cv6_du\CMSIS" -I"C:\Users\xsugar\Documents\MCUXpressoIDE_25.6.136\workspace\cv6_du\CMSIS\m-profile" -I"C:\Users\xsugar\Documents\MCUXpressoIDE_25.6.136\workspace\cv6_du\utilities\str" -O0 -fno-common -g3 -gdwarf-4 -Wall -c -ffunction-sections -fdata-sections -fno-builtin -fmerge-constants -fmacro-prefix-map="$(<D)/"= -mcpu=cortex-m33 -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -D__REDLIB__ -fstack-usage -specs=redlib.specs -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.o)" -MT"$(@:%.o=%.d)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-source

clean-source:
	-$(RM) ./source/bmp280.d ./source/bmp280.o ./source/cv6_du.d ./source/cv6_du.o ./source/semihost_hardfault.d ./source/semihost_hardfault.o

.PHONY: clean-source

