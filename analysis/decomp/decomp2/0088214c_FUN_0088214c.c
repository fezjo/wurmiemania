// 0088214c FUN_0088214c size=473

void FUN_0088214c(int param_1,int *param_2,undefined4 param_3,char param_4,int param_5,
                 undefined4 param_6,undefined4 param_7,int param_8,int param_9,int param_10)

{
  undefined4 uVar1;
  int iVar2;
  byte bVar3;
  int *in_FS_OFFSET;
  int iStackY_78;
  int iStackY_38;
  undefined1 *puStackY_34;
  int iStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  int local_10;
  undefined1 local_c [8];
  
  if (*(int **)(param_1 + 0x20) == (int *)0x0) {
    return;
  }
  puStack_24 = (undefined1 *)0x882173;
  FUN_0086e0fc(*(int **)(param_1 + 0x20));
  puStack_28 = &LAB_00882323;
  iStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_2c;
  if (param_5 < 1) {
    puStack_24 = local_c + 8;
    param_5 = (**(code **)(*(int *)param_2[9] + 0x24))();
    local_10 = param_5;
  }
  else if ((param_5 < 0x8515) || (0x851a < param_5)) {
    local_10 = param_5;
    puStack_24 = local_c + 8;
  }
  else {
    local_10 = 0x8513;
    puStack_24 = local_c + 8;
  }
  uVar1 = FUN_00876a98((int)param_2);
  bVar3 = (byte)uVar1 ^ 1;
  if (bVar3 == 0) {
    iVar2 = (**(code **)(*param_2 + 0x14))();
  }
  else {
    iVar2 = FUN_008769d0(param_2);
  }
  puStackY_34 = (undefined1 *)0x8821e4;
  FUN_0086ed9c(*(int *)(param_1 + 0x18),0,local_10,iVar2);
  if (bVar3 == 0 && param_4 == '\0') {
    puStackY_34 = (undefined1 *)param_9;
    iStackY_38 = param_10;
    glCopyTexSubImage2D();
    FUN_0086d8b4();
    *in_FS_OFFSET = param_5;
    FUN_0086e210(*(int **)(param_1 + 0x20));
    return;
  }
  iVar2 = FUN_0080273c(param_9 * param_8 * 4);
  puStackY_34 = &LAB_008822de;
  iStackY_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStackY_38;
  glReadPixels();
  if (*(byte *)((int)param_2 + 0x1f) < 2) {
    FUN_00876bb0((int)param_2);
    glTexImage2D();
    iStackY_78 = param_5;
  }
  else if ((*PTR_DAT_008c40bc == '\0') || (param_5 != 0xde1)) {
    FUN_00876bb0((int)param_2);
    gluBuild2DMipmaps();
  }
  else {
    glTexParameteri();
    iStackY_78 = param_9;
    FUN_00876bb0((int)param_2);
    glTexImage2D();
  }
  *in_FS_OFFSET = iStackY_78;
  FUN_0080275c(iVar2);
  return;
}

