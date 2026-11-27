// 00891ab0 FUN_00891ab0 size=84

undefined4 FUN_00891ab0(uint *param_1)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  undefined1 uVar5;
  
  if ((DAT_008c8798 != (undefined4 *)0x0) && (iVar4 = DAT_008c8798[2], -1 < iVar4 + -1)) {
    iVar3 = 0;
    uVar5 = true;
    do {
      iVar1 = FUN_00819334(DAT_008c8798,iVar3);
      FUN_00804d40(*(uint **)(iVar1 + 8),param_1);
      if ((bool)uVar5) {
        uVar2 = FUN_00819334(DAT_008c8798,iVar3);
        return uVar2;
      }
      iVar3 = iVar3 + 1;
      iVar4 = iVar4 + -1;
      uVar5 = iVar4 == 0;
    } while (!(bool)uVar5);
  }
  return 0;
}

