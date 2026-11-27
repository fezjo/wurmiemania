// 00804bd0 FUN_00804bd0 size=34

void FUN_00804bd0(undefined1 *param_1,undefined4 *param_2,uint param_3)

{
  uint uVar1;
  
  if ((param_2 == (undefined4 *)0x0) || (uVar1 = param_2[-1], uVar1 == 0)) {
    *param_1 = 0;
    return;
  }
  if ((int)uVar1 <= (int)param_3) {
    param_3 = uVar1;
  }
  *param_1 = (char)param_3;
  FUN_00802944(param_2,(undefined4 *)(param_1 + 1),param_3);
  return;
}

