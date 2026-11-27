// 008034f0 FUN_008034f0 size=28

void FUN_008034f0(undefined4 *param_1,undefined4 param_2)

{
  byte bVar1;
  
  bVar1 = DAT_008c200c & 3;
  if (2 < bVar1) {
    bVar1 = 2;
  }
  FUN_00803410(param_1,param_2,(uint)bVar1);
  return;
}

