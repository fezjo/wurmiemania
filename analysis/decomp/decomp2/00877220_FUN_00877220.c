// 00877220 FUN_00877220 size=170

void FUN_00877220(int param_1,int *param_2)

{
  int iVar1;
  uint uVar2;
  
  *(undefined1 *)(param_1 + 0x60) = 0;
  uVar2 = FUN_00876050(*(int *)(param_1 + 0xc));
  if ((char)uVar2 != '\0') {
    (**(code **)PTR_DAT_008c3f38)();
    glMatrixMode();
    glPushMatrix();
    if (*(char *)(param_1 + 0x1c) == '\0') {
      glLoadMatrixf();
    }
    else {
      glLoadIdentity();
    }
    glMatrixMode();
    (**(code **)PTR_DAT_008c3f38)();
    iVar1 = *(int *)(param_1 + 0x10);
    if (iVar1 == 0) {
      FUN_008764cc(*(int **)(param_1 + 0xc),param_2);
    }
    else if (iVar1 == 1) {
      FUN_008767b8(*(int **)(param_1 + 0xc),(int)param_2,0);
    }
    else if (1 < iVar1) {
      FUN_008767d8(*(int **)(param_1 + 0xc),iVar1 + 1,(int)param_2,0);
    }
    *(undefined1 *)(param_1 + 0x60) = 1;
  }
  return;
}

