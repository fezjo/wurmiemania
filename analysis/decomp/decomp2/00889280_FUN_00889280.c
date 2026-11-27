// 00889280 FUN_00889280 size=632

void FUN_00889280(int param_1)

{
  int iVar1;
  int iVar2;
  undefined4 *puVar3;
  int iVar4;
  byte bVar5;
  undefined4 auStack_1810 [1537];
  
  bVar5 = 0;
  iVar4 = *(int *)(*(int *)(param_1 + 0x98) + 8);
  iVar1 = *(int *)(param_1 + 0x9c);
  iVar2 = *(int *)(iVar1 + 8);
  if (iVar2 == 0) {
    auStack_1810[0x5fc] = 0x3f800000;
    auStack_1810[0x5fb] = 0x3f800000;
    auStack_1810[0x5fa] = 0x3f800000;
    auStack_1810[0x5f9] = 0x3f800000;
    auStack_1810[0x5f8] = 0x8892be;
    glColor4f();
  }
  else if (iVar2 == 1) {
    auStack_1810[0x5fc] = *(undefined4 *)(iVar1 + 0x24);
    auStack_1810[0x5fb] = 0x8892c9;
    glColor4fv();
  }
  else {
    if (iVar2 < iVar4) {
      iVar4 = iVar2;
    }
    auStack_1810[0x5fc] = *(undefined4 *)(iVar1 + 0x24);
    auStack_1810[0x5fb] = 0;
    auStack_1810[0x5fa] = 0x1406;
    auStack_1810[0x5f9] = 4;
    auStack_1810[0x5f8] = 0x8892e3;
    glColorPointer();
    auStack_1810[0x5f8] = 0x8076;
    glEnableClientState();
  }
  auStack_1810[0x5f8] = 0x2000;
  glPushAttrib();
  glDisable();
  if (iVar4 == 0) {
    puVar3 = (undefined4 *)(PTR_DAT_008c3f90 + (uint)bVar5 * -8 + 4);
    auStack_1810[(uint)bVar5 * -2 + 0x5f8] = *puVar3;
    auStack_1810[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 0x5f9] = puVar3[(uint)bVar5 * -2 + 1];
    (auStack_1810 + (uint)bVar5 * -2 + (uint)bVar5 * -2 + 0x5f9)[(uint)bVar5 * -2 + 1] =
         (puVar3 + (uint)bVar5 * -2 + 1)[(uint)bVar5 * -2 + 1];
    glVertexPointer();
    iVar4 = 1;
  }
  else {
    glVertexPointer();
  }
  glEnableClientState();
  if (*(char *)(param_1 + 0xac) != '\0') {
    glDepthMask();
  }
  glPointSize();
  FUN_00888fb0(*(int *)(param_1 + 0xa8));
  if ((*PTR_DAT_008c3ba4 != '\0') && (0x40 < iVar4)) {
    (**(code **)PTR_DAT_008c3f30)();
  }
  switch(*(undefined1 *)(param_1 + 0xa4)) {
  case 0:
    glDisable();
    break;
  case 1:
    glEnable();
    glEnable();
    glAlphaFunc();
    glDisable();
    break;
  case 2:
    glEnable();
    glEnable();
    glAlphaFunc();
    glEnable();
    glBlendFunc();
    break;
  case 3:
    glEnable();
    glEnable();
    glAlphaFunc();
    glEnable();
    glBlendFunc();
    break;
  case 4:
    glEnable();
    glBlendFunc();
    break;
  default:
    FUN_00804914("Assertion failure");
  }
  glDrawArrays();
  if ((*PTR_DAT_008c3ba4 != '\0') && (0x40 < iVar4)) {
    (**(code **)PTR_DAT_008c3d64)();
  }
  FUN_00889010(*(int *)(param_1 + 0xa8));
  if (*(char *)(param_1 + 0xac) != '\0') {
    glDepthMask();
  }
  glDisableClientState();
  if (1 < *(int *)(*(int *)(param_1 + 0x9c) + 8)) {
    glDisableClientState();
  }
  glPopAttrib();
  glAlphaFunc();
  return;
}

