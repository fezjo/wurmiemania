// 00871bb8 FUN_00871bb8 size=39

void FUN_00871bb8(int param_1,undefined4 param_2,undefined4 param_3,float param_4)

{
  int iVar1;
  
  if (*(byte **)(param_1 + 4) != (byte *)0x0) {
    iVar1 = *(int *)(param_1 + 0x10);
    if (iVar1 < 0) {
      iVar1 = iVar1 + 3;
    }
    FUN_00870fe4(*(byte **)(param_1 + 4),iVar1 >> 2,iVar1 >> 2,param_4);
  }
  return;
}

