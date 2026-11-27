// 008448b0 FUN_008448b0 size=127

void FUN_008448b0(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_EDX;
  
  uVar2 = FUN_00842560(param_1);
  if ((char)uVar2 == '\0') {
    *(undefined4 *)(param_1 + 0x24) = 0;
  }
  else {
    iVar3 = FUN_0084260c(param_1);
    *(int *)(param_1 + 0x24) = *(int *)(param_1 + 0x20) - iVar3;
  }
  if (*(int *)(param_1 + 0x14) != 0) {
    cVar1 = FUN_008425d8(*(int *)(param_1 + 0x14));
    if (cVar1 == '\0') {
      FUN_008448b0(*(int *)(param_1 + 0x14),extraout_EDX,extraout_ECX,param_4);
    }
  }
  iVar3 = FUN_00842bb4(param_1);
  uVar2 = extraout_ECX_00;
  if (iVar3 != 0) {
    iVar3 = FUN_00842bb4(param_1);
    FUN_00842b0c(iVar3,*(undefined4 *)(param_1 + 0x20));
    uVar2 = extraout_ECX_01;
  }
  FUN_00842e84(*(int *)(param_4 + -4),*(int *)(param_1 + 0x14),uVar2);
  return;
}

