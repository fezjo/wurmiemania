// 00804a24 FUN_00804a24 size=46

void FUN_00804a24(int *param_1,undefined4 *param_2,uint param_3)

{
  undefined4 *puVar1;
  
  puVar1 = FUN_008049f8(param_3);
  if (param_2 != (undefined4 *)0x0) {
    FUN_00802944(param_2,puVar1,param_3);
  }
  FUN_00804934(param_1);
  *param_1 = (int)puVar1;
  return;
}

