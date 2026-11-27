// 0083f88c FUN_0083f88c size=100

undefined4 FUN_0083f88c(int *param_1,int param_2,undefined4 param_3)

{
  int *piVar1;
  undefined4 uVar2;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 uVar3;
  undefined4 unaff_EBX;
  undefined4 uVar4;
  undefined4 local_14;
  
  uVar4 = CONCAT31((int3)((uint)unaff_EBX >> 8),1);
  local_14 = param_3;
  piVar1 = FUN_008509e8(param_1);
  uVar3 = extraout_ECX;
  if ((((piVar1 != (int *)0x0) && (param_1 != piVar1)) && (*(char *)((int)piVar1 + 0x22d) != '\0'))
     && (uVar2 = FUN_0083f88c(piVar1,param_2,extraout_ECX), uVar3 = extraout_ECX_00,
        (char)uVar2 != '\0')) {
    return uVar4;
  }
  if ((*(byte *)((int)param_1 + 0x51) & 0x10) == 0) {
    local_14 = CONCAT31(local_14._1_3_,*(undefined1 *)(param_2 + 4));
    FUN_00803d80(param_1,&local_14,uVar3);
    *(ushort *)(param_2 + 4) = (ushort)(byte)local_14;
    if (*(char *)(param_2 + 4) == '\0') {
      return uVar4;
    }
  }
  return 0;
}

