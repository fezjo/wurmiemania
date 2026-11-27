// 00877ce4 FUN_00877ce4 size=168

undefined4 FUN_00877ce4(int param_1,int param_2,undefined4 param_3)

{
  char cVar1;
  undefined4 uVar2;
  int extraout_EDX;
  int extraout_EDX_00;
  int iVar3;
  
  if (*(int *)(param_1 + 0x38) != 0) {
    uVar2 = FUN_00878324(*(int *)(param_1 + 0x38),param_2);
    return uVar2;
  }
  iVar3 = param_2;
  if ((byte)(*(char *)(param_1 + 0x20) - 3U) < 2) {
    glAlphaFunc(*(char *)(param_1 + 0x20) + -5,param_2,param_3,0x204,0);
    iVar3 = extraout_EDX;
  }
  if ((((*(byte *)(param_1 + 0x34) & 2) != 0) && (0 < *(int *)(param_2 + 0x54))) &&
     (*(int *)(param_2 + 0x54) = *(int *)(param_2 + 0x54) + -1, *(int *)(param_2 + 0x54) == 0)) {
    FUN_0086eadc(*(int *)(param_2 + 0x5c),CONCAT31((int3)((uint)iVar3 >> 8),8));
    iVar3 = extraout_EDX_00;
  }
  if ((((*(byte *)(param_1 + 0x34) & 1) != 0) && (0 < *(int *)(param_2 + 0x50))) &&
     (*(int *)(param_2 + 0x50) = *(int *)(param_2 + 0x50) + -1, *(int *)(param_2 + 0x50) == 0)) {
    FUN_0086eadc(*(int *)(param_2 + 0x5c),CONCAT31((int3)((uint)iVar3 >> 8),7));
  }
  if (((*(int *)(param_1 + 0x24) == 0) || (*(char *)(*(int *)(param_1 + 0x24) + 0x22) != '\0')) ||
     (cVar1 = FUN_00877614(*(int *)(param_1 + 0x28),0), cVar1 != '\0')) {
    if (*(int *)(param_1 + 0x28) != 0) {
      FUN_00877588(*(int *)(param_1 + 0x28),param_2);
    }
  }
  else {
    FUN_00876754(*(int *)(param_1 + 0x24),param_2);
  }
  return 0;
}

