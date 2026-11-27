// 00844458 FUN_00844458 size=133

void FUN_00844458(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  
  if (param_1 != 0) {
    iVar2 = FUN_00842ba8(param_1);
    if ((iVar2 == 0) && (param_1 != *(int *)(*(int *)(param_4 + -4) + 100))) {
      cVar1 = FUN_008425d8(param_1);
      if (cVar1 != '\0') {
        if (*(int *)(*(int *)(param_4 + -4) + 100) == *(int *)(param_1 + 0x14)) {
          FUN_00842af8(param_1,*(undefined4 *)(*(int *)(param_4 + -4) + 0x68));
        }
        else {
          uVar3 = FUN_00842ad0(*(int *)(*(int *)(param_1 + 0x14) + 0x14));
          FUN_00842af8(param_1,uVar3);
        }
      }
    }
    iVar2 = param_4;
    iVar4 = FUN_00842bd0(param_1);
    FUN_00844458(iVar4,extraout_EDX,extraout_ECX,iVar2);
    iVar2 = FUN_00842ba8(param_1);
    FUN_00844458(iVar2,extraout_EDX_00,extraout_ECX_00,param_4);
  }
  return;
}

