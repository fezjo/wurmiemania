// 00805288 FUN_00805288 size=65

void FUN_00805288(int *param_1,UINT param_2)

{
  uint uVar1;
  undefined4 *puVar2;
  
  puVar2 = (undefined4 *)0x0;
  if (0 < (int)param_2) {
    puVar2 = (undefined4 *)FUN_00805018(param_2);
    uVar1 = FUN_008051ac(*param_1);
    if (0 < (int)uVar1) {
      if ((int)param_2 < (int)uVar1) {
        uVar1 = param_2;
      }
      FUN_00802944((undefined4 *)*param_1,puVar2,uVar1 * 2);
    }
  }
  FUN_00805030(param_1,puVar2);
  return;
}

