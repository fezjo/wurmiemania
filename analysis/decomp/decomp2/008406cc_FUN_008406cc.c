// 008406cc FUN_008406cc size=144

void FUN_008406cc(int param_1,int param_2)

{
  bool bVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  
  bVar1 = FUN_00840b60(param_1);
  if (bVar1) {
    if (*(int *)(param_1 + 0x30) != 0) {
      FUN_0083b254(*(int *)(param_1 + 0x30),0xb034,1,0);
    }
    if (*(int *)(param_2 + 4) == 0) {
      InvalidateRect(*(HWND *)(param_1 + 0x180),(RECT *)0x0,
                     -(uint)((*(byte *)(param_1 + 0x50) & 0x40) == 0));
      iVar2 = FUN_00831b1c();
      uVar3 = FUN_00831bfc(iVar2);
      if ((char)uVar3 != '\0') {
        iVar2 = FUN_0083d5b8(param_1);
        if (-1 < iVar2 + -1) {
          iVar6 = 0;
          do {
            iVar4 = FUN_0083d57c(param_1,iVar6);
            if ((*(byte *)(iVar4 + 0x52) & 4) != 0) {
              piVar5 = (int *)FUN_0083d57c(param_1,iVar6);
              (**(code **)(*piVar5 + 0x7c))();
            }
            iVar6 = iVar6 + 1;
            iVar2 = iVar2 + -1;
          } while (iVar2 != 0);
        }
      }
    }
  }
  return;
}

