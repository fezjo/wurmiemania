// 00894bf4 FUN_00894bf4 size=56

void FUN_00894bf4(int param_1,int param_2)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  iVar2 = *(int *)(param_1 + 4);
  bVar1 = false;
  if (iVar2 != 0) {
    while ((iVar2 != 0 && (!bVar1))) {
      if (param_2 == *(int *)(iVar2 + 0x20)) {
        FUN_00894bb8(param_1,iVar3);
        bVar1 = true;
      }
      else {
        iVar3 = iVar3 + 1;
        iVar2 = *(int *)(iVar2 + 4);
      }
    }
  }
  return;
}

