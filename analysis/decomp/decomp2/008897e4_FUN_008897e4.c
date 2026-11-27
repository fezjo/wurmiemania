// 008897e4 FUN_008897e4 size=242

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_008897e4(int param_1)

{
  glPushAttrib();
  glDisable();
  if (*(short *)(param_1 + 0x9c) != -1) {
    glEnable();
    glEnable();
    glBlendFunc();
    glLineStipple();
  }
  if (*(char *)(param_1 + 0xa4) == '\0') {
    glDisable();
  }
  else {
    glEnable();
    glEnable();
    glBlendFunc();
  }
  glLineWidth();
  if (*(float *)(*(int *)(param_1 + 0x98) + 0x24) == _DAT_008898d8) {
    FUN_008742ac(*(int *)(param_1 + 0x98));
    glColor3fv();
    return;
  }
  if (*(char *)(param_1 + 0xa4) == '\0') {
    glEnable();
    glBlendFunc();
  }
  FUN_008742ac(*(int *)(param_1 + 0x98));
  glColor4fv();
  return;
}

