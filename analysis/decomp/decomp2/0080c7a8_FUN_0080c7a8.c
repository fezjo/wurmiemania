// 0080c7a8 FUN_0080c7a8 size=24

undefined4 FUN_0080c7a8(int *param_1)

{
  uint uVar1;
  
  uVar1 = FUN_0080c728(param_1);
  return *(undefined4 *)(&DAT_008c2270 + (uVar1 & 0xff) * 8);
}

