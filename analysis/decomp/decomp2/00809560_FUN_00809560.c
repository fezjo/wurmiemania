// 00809560 FUN_00809560 size=88

void FUN_00809560(int param_1,byte *param_2,uint param_3)

{
  undefined4 uVar1;
  undefined1 uStack_35;
  undefined4 auStack_34 [8];
  undefined1 *local_14;
  undefined1 local_10;
  
  if (0x1f < param_3) {
    param_3 = 0x1f;
  }
  uVar1 = FUN_0080cd8c(param_2,param_3 - 1);
  if ((char)uVar1 == '\x01') {
    param_3 = param_3 - 1;
  }
  FUN_00809314(auStack_34,(undefined4 *)param_2,param_3);
  local_14 = (undefined1 *)auStack_34;
  *(undefined1 *)((int)auStack_34 + param_3) = 0;
  local_10 = 6;
  FUN_00808810((undefined4 *)(&PTR_PTR_008c2190)[param_1],&local_14,0);
  return;
}

