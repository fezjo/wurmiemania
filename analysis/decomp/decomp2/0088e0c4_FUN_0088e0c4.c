// 0088e0c4 FUN_0088e0c4 size=76

void FUN_0088e0c4(int param_1)

{
  int *piVar1;
  int iVar2;
  
  FUN_0088d5ac(param_1,-1);
  FUN_00805c1c((int *)(param_1 + 0x70),(int)PTR_DAT_0088cbc8,1,0);
  iVar2 = *(int *)(*(int *)(param_1 + 0x54) + 8) + -1;
  if (-1 < iVar2) {
    do {
      piVar1 = (int *)FUN_00819334(*(undefined4 **)(param_1 + 0x54),iVar2);
      (**(code **)(*piVar1 + 0x34))(piVar1,param_1);
      iVar2 = iVar2 + -1;
    } while (iVar2 != -1);
  }
  return;
}

