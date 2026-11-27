// 0083f7c4 FUN_0083f7c4 size=101

undefined4 FUN_0083f7c4(int *param_1,int param_2)

{
  byte bVar1;
  int *piVar2;
  undefined4 uVar3;
  undefined4 extraout_ECX;
  undefined4 unaff_EBX;
  undefined4 uVar4;
  
  uVar4 = CONCAT31((int3)((uint)unaff_EBX >> 8),1);
  piVar2 = FUN_008509e8(param_1);
  if ((((piVar2 != (int *)0x0) && (param_1 != piVar2)) && (*(char *)((int)piVar2 + 0x22d) != '\0'))
     && (uVar3 = FUN_0083f7c4(piVar2,param_2), (char)uVar3 != '\0')) {
    return uVar4;
  }
  bVar1 = FUN_008508f0(*(uint *)(param_2 + 8));
  if (((*(byte *)((int)param_1 + 0x51) & 0x10) == 0) &&
     (FUN_00803d80(param_1,param_2 + 4,CONCAT31((int3)((uint)extraout_ECX >> 8),bVar1)),
     *(short *)(param_2 + 4) == 0)) {
    return uVar4;
  }
  return 0;
}

