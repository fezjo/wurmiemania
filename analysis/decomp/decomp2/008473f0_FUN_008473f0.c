// 008473f0 FUN_008473f0 size=76

void FUN_008473f0(int *param_1,undefined4 param_2,undefined4 param_3,undefined1 param_4,byte param_5
                 ,byte param_6,undefined4 param_7,undefined4 param_8)

{
  bool bVar1;
  
  bVar1 = FUN_00846d98((int)param_1);
  if (bVar1) {
    (**(code **)(*param_1 + 0x30))
              (param_1,param_7,param_2,
               CONCAT31((int3)((*(uint *)(&DAT_008c2c44 + (uint)param_6 * 4) |
                               *(uint *)(&DAT_008c2c54 + (uint)param_5 * 4)) >> 8),param_4),
               *(uint *)(&DAT_008c2c44 + (uint)param_6 * 4) |
               *(uint *)(&DAT_008c2c54 + (uint)param_5 * 4),param_8,param_3);
  }
  return;
}

