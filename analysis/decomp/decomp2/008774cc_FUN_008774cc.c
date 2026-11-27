// 008774cc FUN_008774cc size=186

void FUN_008774cc(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  undefined1 local_14 [4];
  
  if (*PTR_DAT_008c3ebc != '\0') {
    uVar4 = 0;
    glGetIntegerv();
    iVar1 = FUN_0081a0a0(param_1);
    if (-1 < iVar1 + -1) {
      iVar3 = 0;
      do {
        iVar2 = FUN_00877600(param_1,iVar3);
        if (*(int *)(iVar2 + 0x10) < (int)local_14) {
          iVar2 = FUN_00877600(param_1,iVar3);
          FUN_00877220(iVar2,(int *)0x84e2);
          iVar2 = FUN_00877600(param_1,iVar3);
          if (*(char *)(iVar2 + 0x60) != '\0') {
            iVar2 = FUN_00877600(param_1,iVar3);
            if (0 < *(int *)(iVar2 + 0x10)) {
              iVar2 = FUN_00877600(param_1,iVar3);
              if (*(char *)(*(int *)(iVar2 + 0xc) + 0x34) == '\0') {
                iVar2 = FUN_00877600(param_1,iVar3);
                uVar4 = uVar4 | 1 << ((byte)*(undefined4 *)(iVar2 + 0x10) & 0x1f);
              }
            }
          }
        }
        iVar3 = iVar3 + 1;
        iVar1 = iVar1 + -1;
      } while (iVar1 != 0);
    }
    if (uVar4 != 0) {
      FUN_0086bf84(uVar4);
    }
  }
  return;
}

