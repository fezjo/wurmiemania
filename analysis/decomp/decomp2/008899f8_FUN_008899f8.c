// 008899f8 FUN_008899f8 size=52

uint FUN_008899f8(int param_1,undefined4 param_2,undefined4 param_3)

{
  int *piVar1;
  int iVar2;
  uint uVar3;
  
  piVar1 = (int *)FUN_00803d80(*(int **)(param_1 + 4),param_2,param_3);
  iVar2 = FUN_00803d34(piVar1,(int)PTR_PTR_00887138);
  uVar3 = FUN_00860610((int *)(*(int *)(iVar2 + 0xb0) + 0x18),
                       (int *)(*(int *)(param_1 + 0x1c) + 0x18));
  return uVar3 ^ 1;
}

