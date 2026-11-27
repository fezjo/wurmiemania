// 00871c24 FUN_00871c24 size=472

void FUN_00871c24(int param_1,int param_2,byte param_3,int *param_4,int *param_5,int param_6)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int *in_FS_OFFSET;
  int iStack_5c;
  int iStack_38;
  undefined1 *puStack_34;
  int iStack_30;
  undefined4 uStack_2c;
  int *piStack_28;
  int local_18;
  int local_14;
  byte local_d;
  int local_c;
  undefined4 local_8;
  
  if (*(int *)(param_1 + 0x10) < 1) {
    return;
  }
  piStack_28 = (int *)0x871c51;
  local_d = param_3;
  local_c = param_2;
  local_8 = param_1;
  iVar1 = FUN_0086d1ec(*(int *)(param_1 + 8));
  piStack_28 = (int *)0x871c5e;
  iVar2 = FUN_0086d1ec(*(int *)(local_8 + 0xc));
  piStack_28 = &local_14;
  uStack_2c = 0xd33;
  iStack_30 = 0x871c6e;
  glGetIntegerv();
  if (local_14 < iVar1) {
    iVar1 = local_14;
  }
  if (local_14 < iVar2) {
    iVar2 = local_14;
  }
  *param_5 = iVar1;
  *param_4 = iVar2;
  iStack_30 = 0x871c8f;
  uVar3 = FUN_00871c00(param_6);
  if ((char)uVar3 == '\0') {
    if ((iVar1 == *(int *)(local_8 + 8)) && (iVar2 == *(int *)(local_8 + 0xc))) {
      local_18 = *(int *)(local_8 + 4);
    }
    else {
      iStack_30 = 0x871caf;
      local_18 = FUN_0080273c(iVar1 * iVar2 * 4);
      puStack_34 = (undefined1 *)0x1401;
      iStack_38 = iVar2;
      iStack_30 = local_18;
      gluScaleImage();
    }
  }
  else {
    local_18 = *(int *)(local_8 + 4);
  }
  puStack_34 = &LAB_00871df3;
  iStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_38;
  iStack_30 = (int)register0x00000010 + -4;
  uVar3 = FUN_00871c00(param_6);
  if ((char)uVar3 == '\0') {
    if (local_d < 2) {
      iStack_5c = local_c;
      glTexImage2D();
    }
    else if ((*PTR_DAT_008c40bc == '\0') || (local_c != 0xde1)) {
      gluBuild2DMipmaps();
    }
    else {
      glTexParameteri();
      glTexImage2D();
      iStack_5c = iVar1;
    }
  }
  else {
    if (local_c != 0x84f5) {
      FUN_00804914("NV Float-type texture must use GL_TEXTURE_RECTANGLE_NV");
    }
    iStack_5c = local_c;
    glTexImage2D();
  }
  *in_FS_OFFSET = iStack_5c;
  if (*(int *)(local_8 + 4) != local_18) {
    FUN_0080275c(local_18);
  }
  return;
}

