// 0081d394 FUN_0081d394 size=119

void FUN_0081d394(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  
  iVar1 = FUN_008220b0(param_1);
  if (-1 < iVar1 + -1) {
    iVar4 = 0;
    do {
      iVar2 = FUN_00822084(param_1,iVar4);
      if ((*(byte *)(iVar2 + 0x24) & 4) != 0) {
        iVar2 = FUN_00805a60(*(int *)(param_4 + -4));
        FUN_00805c1c((int *)(param_4 + -4),(int)PTR_DAT_0081d334,1,iVar2 + 1);
        uVar3 = FUN_00822084(param_1,iVar4);
        iVar2 = FUN_00805a60(*(int *)(param_4 + -4));
        *(undefined4 *)(*(int *)(param_4 + -4) + -4 + iVar2 * 4) = uVar3;
      }
      iVar4 = iVar4 + 1;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  return;
}

