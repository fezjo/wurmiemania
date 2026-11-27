// 0083dde0 FUN_0083dde0 size=71

void FUN_0083dde0(int *param_1)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  
  if (param_1[0x60] != 0) {
    if ((param_1[0x67] != 0) && (iVar2 = *(int *)(param_1[0x67] + 8), -1 < iVar2 + -1)) {
      iVar3 = 0;
      do {
        piVar1 = (int *)FUN_00819334((undefined4 *)param_1[0x67],iVar3);
        FUN_0083dde0(piVar1);
        iVar3 = iVar3 + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
    }
    (**(code **)(*param_1 + 0xb0))();
  }
  return;
}

