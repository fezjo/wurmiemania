// 00871b90 FUN_00871b90 size=39

void FUN_00871b90(int param_1,undefined4 param_2,undefined4 param_3,float param_4)

{
  int iVar1;
  
  if (*(byte **)(param_1 + 4) != (byte *)0x0) {
    iVar1 = *(int *)(param_1 + 0x10);
    if (iVar1 < 0) {
      iVar1 = iVar1 + 3;
    }
    FUN_0087114c(*(byte **)(param_1 + 4),iVar1 >> 2,iVar1 >> 2,param_4);
  }
  return;
}

