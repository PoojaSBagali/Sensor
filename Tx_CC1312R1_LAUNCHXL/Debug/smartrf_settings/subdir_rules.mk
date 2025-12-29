################################################################################
# Automatically-generated file. Do not edit!
################################################################################

SHELL = cmd.exe

# Each subdirectory must supply rules for building sources it contributes
smartrf_settings/%.o: ../smartrf_settings/%.c $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'Building file: "$<"'
	@echo 'Invoking: Arm Compiler'
	"C:/ti/ti_cgt_tiarmclang_3.2.2.LTS/bin/tiarmclang.exe" -c -mcpu=cortex-m4 -mfloat-abi=hard -mfpu=fpv4-sp-d16 -mlittle-endian -mthumb -I"C:/Users/eTech Prowess/workspace_v12/rfEchoTx_CC1312R1_LAUNCHXL_tirtos7_ticlang" -I"C:/Users/eTech Prowess/workspace_v12/rfEchoTx_CC1312R1_LAUNCHXL_tirtos7_ticlang/Debug" -I"C:/ti/simplelink_cc13xx_cc26xx_sdk_8_31_00_11/source" -I"C:/ti/simplelink_cc13xx_cc26xx_sdk_8_31_00_11/kernel/tirtos7/packages" -I"C:/ti/simplelink_cc13xx_cc26xx_sdk_8_31_00_11/source/ti/posix/ticlang" -gdwarf-3 -march=armv7e-m -MMD -MP -MF"smartrf_settings/$(basename $(<F)).d_raw" -MT"$(@)" -I"C:/Users/eTech Prowess/workspace_v12/rfEchoTx_CC1312R1_LAUNCHXL_tirtos7_ticlang/Debug/syscfg"  $(GEN_OPTS__FLAG) -o"$@" "$<"
	@echo 'Finished building: "$<"'
	@echo ' '


