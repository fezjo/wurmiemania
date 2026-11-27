// 00876958 FUN_00876958 size=118

void FUN_00876958(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  
  (**(code **)PTR_DAT_008c3f38)();
  FUN_008764a4(param_1);
  iVar1 = (**(code **)(**(int **)(param_1 + 0x24) + 0x24))();
  if ((iVar1 != 0xde1) || ((param_4 != 0 && (*(char *)(param_4 + 0x24) == '\0')))) {
    glMatrixMode();
    glLoadIdentity();
    glMatrixMode();
  }
  (**(code **)(**(int **)(param_1 + 0x24) + 0x24))();
  glDisable();
  (**(code **)PTR_DAT_008c3f38)();
  return;
}

