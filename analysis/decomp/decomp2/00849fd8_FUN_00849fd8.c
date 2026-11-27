// 00849fd8 FUN_00849fd8 size=96

void FUN_00849fd8(int param_1,int param_2,byte param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = FUN_0084baa4(param_1);
  if (-1 < iVar1 + -1) {
    iVar3 = 0;
    do {
      if (iVar3 < param_2) {
        iVar2 = FUN_0084bab4(param_1,iVar3);
        if (param_3 < *(byte *)(iVar2 + 0x3f)) {
          FUN_008490e0((undefined4 *)PTR_PTR_008c3bfc);
        }
      }
      else {
        iVar2 = FUN_0084bab4(param_1,iVar3);
        if (*(byte *)(iVar2 + 0x3f) < param_3) {
          iVar2 = FUN_0084bab4(param_1,iVar3);
          *(byte *)(iVar2 + 0x3f) = param_3;
        }
      }
      iVar3 = iVar3 + 1;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  return;
}

