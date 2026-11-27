// 00804c62 FUN_00804c62 size=67

void FUN_00804c62(int *param_1,undefined4 *param_2,undefined4 *param_3)

{
  undefined4 *puVar1;
  
  puVar1 = FUN_008049f8(param_2[-1] + param_3[-1]);
  FUN_00802944(param_2,puVar1,param_2[-1]);
  FUN_00802944(param_3,(undefined4 *)((int)puVar1 + param_2[-1]),param_3[-1]);
  if (puVar1 != (undefined4 *)0x0) {
    puVar1[-2] = puVar1[-2] + -1;
  }
  FUN_00804988(param_1,puVar1);
  return;
}

