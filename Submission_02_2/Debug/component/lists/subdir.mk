################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../component/lists/fsl_component_generic_list.c 

C_DEPS += \
./component/lists/fsl_component_generic_list.d 

OBJS += \
./component/lists/fsl_component_generic_list.o 


# Each subdirectory must supply rules for building sources it contributes
component/lists/%.o: ../component/lists/%.c component/lists/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: MCU C Compiler'
	arm-none-eabi-gcc -D__REDLIB__ -DCPU_MCXN947VDF -DCPU_MCXN947VDF_cm33 -DCPU_MCXN947VDF_cm33_core0 -DSDK_OS_BAREMETAL -DSERIAL_PORT_TYPE_UART=1 -DSDK_DEBUGCONSOLE=1 -DCR_INTEGER_PRINTF -DPRINTF_FLOAT_ENABLE=0 -D__MCUXPRESSO -D__USE_CMSIS -DDEBUG -I"K:\pv192_cv3\xsugar\board" -I"K:\pv192_cv3\xsugar\source" -I"K:\pv192_cv3\xsugar\drivers" -I"K:\pv192_cv3\xsugar\device" -I"K:\pv192_cv3\xsugar\utilities\debug_console" -I"K:\pv192_cv3\xsugar\component\uart" -I"K:\pv192_cv3\xsugar\utilities\debug_console\config" -I"K:\pv192_cv3\xsugar\component\serial_manager" -I"K:\pv192_cv3\xsugar\component\lists" -I"K:\pv192_cv3\xsugar\device\periph" -I"K:\pv192_cv3\xsugar\utilities" -I"K:\pv192_cv3\xsugar\CMSIS" -I"K:\pv192_cv3\xsugar\CMSIS\m-profile" -I"K:\pv192_cv3\xsugar\utilities\str" -O0 -fno-common -g3 -gdwarf-4 -Wall -c -ffunction-sections -fdata-sections -fno-builtin -fmerge-constants -fmacro-prefix-map="$(<D)/"= -mcpu=cortex-m33 -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -D__REDLIB__ -fstack-usage -specs=redlib.specs -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.o)" -MT"$(@:%.o=%.d)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-component-2f-lists

clean-component-2f-lists:
	-$(RM) ./component/lists/fsl_component_generic_list.d ./component/lists/fsl_component_generic_list.o

.PHONY: clean-component-2f-lists

