// 008827e8 FUN_008827e8 size=699

void FUN_008827e8(int param_1,int *param_2,undefined4 param_3)

{
  float fVar1;
  int iVar2;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_EDX;
  float *in_FS_OFFSET;
  bool bVar3;
  float fStack_50;
  undefined1 *puStack_4c;
  int iStack_48;
  float fStack_44;
  undefined1 *puStack_40;
  float local_2c;
  float local_28;
  undefined4 local_24;
  undefined4 local_20;
  LARGE_INTEGER local_1c;
  LARGE_INTEGER local_14;
  undefined4 local_8;
  
  if ((*(char *)(param_1 + 0x1c) != '\0') || (*(int *)(param_1 + 0x20) == 0)) {
    return;
  }
  puStack_40 = (undefined1 *)0x882828;
  local_8 = param_1;
  FUN_00879a14(*(uint *)(param_1 + 0x110),&local_2c,param_3,*(float *)(param_1 + 0x114));
  if ((*(char *)(local_8 + 0x138) != '\0') && (*(int *)(local_8 + 0x134) != 0)) {
    FUN_0086e0fc(*(int **)(local_8 + 0x20));
    puStack_40 = &LAB_00882904;
    fStack_44 = *in_FS_OFFSET;
    *in_FS_OFFSET = (float)&fStack_44;
    iStack_48 = local_20;
    puStack_4c = (undefined1 *)local_24;
    fStack_50 = local_28;
    glClearColor();
    FUN_008824bc();
    glMatrixMode();
    glLoadIdentity();
    glMatrixMode();
    glLoadIdentity();
    glRasterPos2f();
    fVar1 = *(float *)(local_8 + 0x144);
    glDrawPixels();
    if ((*(byte *)(local_8 + 0x120) & 1) == 0) {
      (**(code **)(**(int **)(local_8 + 0x20) + 0x10))();
    }
    *in_FS_OFFSET = fVar1;
    FUN_0086e210(*(int **)(local_8 + 0x20));
    return;
  }
  FUN_00870ee0(&local_1c);
  iVar2 = *(int *)(local_8 + 0x130);
  if ((iVar2 != 0) && (*(int *)(iVar2 + 0x5c) != 0)) {
    FUN_0087d250(iVar2);
    FUN_00880d88(*(int *)(*(int *)(local_8 + 0x130) + 0x5c),local_8,extraout_ECX);
  }
  *(undefined1 *)(local_8 + 0x1c) = 1;
  puStack_40 = &LAB_00882b01;
  fStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = (float)&fStack_44;
  iStack_48 = 0x88295f;
  FUN_0086e0fc(*(int **)(local_8 + 0x20));
  puStack_4c = &LAB_00882aa5;
  fStack_50 = *in_FS_OFFSET;
  *in_FS_OFFSET = (float)&fStack_50;
  iStack_48 = (int)register0x00000010 + -4;
  if (*(int *)(local_8 + 0x14c) == 0) {
    iStack_48 = (int)register0x00000010 + -4;
    FUN_00870ee0((LARGE_INTEGER *)(local_8 + 0x158));
  }
  *(undefined4 *)(local_8 + 0x124) = 0x60;
  FUN_0086d8b4();
  FUN_00881fcc(local_8);
  glClearColor();
  FUN_008824bc();
  FUN_0086d800();
  FUN_00882644(local_8,(int *)(local_8 + 0xfc),*(int *)(local_8 + 0x124),param_2,'\0');
  FUN_0086d800();
  if ((*(byte *)(local_8 + 0x120) & 1) == 0) {
    (**(code **)(**(int **)(local_8 + 0x20) + 0x10))();
  }
  *(int *)(local_8 + 0x14c) = *(int *)(local_8 + 0x14c) + 1;
  FUN_00870ee0(&local_14);
  *(float *)(local_8 + 0x160) =
       (float)((float10)CONCAT44((local_14.s.HighPart - local_1c.s.HighPart) -
                                 (uint)(local_14.s.LowPart < local_1c.s.LowPart),
                                 local_14.s.LowPart - local_1c.s.LowPart) /
              (float10)CONCAT44(DAT_008c871c,DAT_008c8718));
  bVar3 = local_14.s.LowPart < *(uint *)(local_8 + 0x158);
  local_14.s.LowPart = local_14.s.LowPart - *(uint *)(local_8 + 0x158);
  local_14.s.HighPart = (local_14.s.HighPart - *(int *)(local_8 + 0x15c)) - (uint)bVar3;
  if (local_14.s.HighPart == 0) {
    if (local_14.s.LowPart == 0) goto LAB_00882a87;
  }
  else if (local_14.s.HighPart < 1) goto LAB_00882a87;
  iVar2 = FUN_00805734(*(int *)(local_8 + 0x14c),*(int *)(local_8 + 0x14c) >> 0x1f,extraout_ECX_00,
                       DAT_008c8718);
  *(float *)(local_8 + 0x150) =
       (float)((float10)CONCAT44(extraout_EDX,iVar2) /
              (float10)CONCAT44(local_14.s.HighPart,local_14.s.LowPart));
LAB_00882a87:
  FUN_0086d800();
  *in_FS_OFFSET = local_2c;
  FUN_0086e210(*(int **)(local_8 + 0x20));
  return;
}

