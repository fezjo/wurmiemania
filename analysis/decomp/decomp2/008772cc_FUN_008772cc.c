// 008772cc FUN_008772cc size=126

void FUN_008772cc(int param_1,int param_2)

{
  int iVar1;
  
  if (*(char *)(param_1 + 0x60) != '\0') {
    iVar1 = *(int *)(param_1 + 0x10);
    if (iVar1 == 0) {
      FUN_00876754(*(int *)(param_1 + 0xc),param_2);
    }
    else if (iVar1 == 1) {
      FUN_008767c8(*(int *)(param_1 + 0xc),param_2,0);
    }
    else if (1 < iVar1) {
      FUN_00876958(*(int *)(param_1 + 0xc),iVar1 + 1,param_2,0);
    }
    (**(code **)PTR_DAT_008c3f38)();
    glMatrixMode();
    glPopMatrix();
    glMatrixMode();
    (**(code **)PTR_DAT_008c3f38)();
    *(undefined1 *)(param_1 + 0x60) = 0;
  }
  return;
}

