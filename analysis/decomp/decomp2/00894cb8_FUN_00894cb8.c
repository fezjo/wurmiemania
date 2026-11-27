// 00894cb8 FUN_00894cb8 size=48

void FUN_00894cb8(int param_1,int param_2)

{
  bool bVar1;
  int iVar2;
  
  iVar2 = *(int *)(param_1 + 4);
  bVar1 = false;
  if (iVar2 != 0) {
    while ((iVar2 != 0 && (!bVar1))) {
      if (param_2 == *(int *)(iVar2 + 0x20)) {
        (**(code **)(**(int **)(iVar2 + 0x38) + 0x3c))(*(int **)(iVar2 + 0x38),0);
        bVar1 = true;
      }
      else {
        iVar2 = *(int *)(iVar2 + 4);
      }
    }
  }
  return;
}

