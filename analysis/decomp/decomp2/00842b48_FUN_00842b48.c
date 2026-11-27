// 00842b48 FUN_00842b48 size=93

void FUN_00842b48(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 extraout_ECX;
  
  iVar1 = *(int *)(param_1 + 8);
  do {
    if (iVar1 == 0) {
      return;
    }
    iVar2 = FUN_00842ad0(iVar1);
    iVar3 = FUN_0084260c(iVar1);
    if (iVar2 < iVar3) {
LAB_00842b7c:
      FUN_008427b8(param_1);
      FUN_00842e84(*(int *)(param_1 + 0x1c),param_1,extraout_ECX);
    }
    else {
      iVar2 = FUN_00842ad0(iVar1);
      iVar3 = FUN_00842654(param_1);
      if (iVar3 < iVar2) goto LAB_00842b7c;
    }
    FUN_00842b48(iVar1);
    iVar1 = *(int *)(iVar1 + 0xc);
  } while( true );
}

