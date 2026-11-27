// 00857444 FUN_00857444 size=37

void FUN_00857444(int param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 *puVar1;
  
  puVar1 = (undefined4 *)FUN_0080273c(0xc);
  *puVar1 = *(undefined4 *)(param_1 + 0x5c);
  puVar1[1] = param_2;
  puVar1[2] = param_3;
  *(undefined4 **)(param_1 + 0x5c) = puVar1;
  return;
}

