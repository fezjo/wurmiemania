// 00881cd4 FUN_00881cd4 size=362

void FUN_00881cd4(int param_1,undefined4 param_2,char param_3)

{
  int iVar1;
  int *piVar2;
  undefined4 extraout_ECX;
  float *in_FS_OFFSET;
  float fStack_4c;
  undefined1 *puStack_48;
  undefined1 *puStack_44;
  float fStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  float fStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 *local_1c;
  float local_18 [4];
  float local_8;
  
  puStack_2c = (undefined1 *)(local_18 + 5);
  local_1c = (undefined4 *)0x0;
  puStack_30 = &LAB_00881e91;
  fStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = (float)&fStack_34;
  puStack_38 = (undefined1 *)0x881cff;
  local_8 = (float)param_1;
  FUN_00881ecc(param_1);
  *(undefined1 *)((int)local_8 + 0x1c) = 1;
  puStack_3c = &LAB_00881e74;
  fStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = (float)&fStack_40;
  puStack_44 = (undefined1 *)0x881d20;
  puStack_38 = (undefined1 *)(local_18 + 5);
  iVar1 = FUN_0086e6b8(*(undefined4 *)PTR_DAT_008c3d08);
  *(int *)((int)local_8 + 0x20) = iVar1;
  if (iVar1 == 0) {
    puStack_44 = (undefined1 *)0x881d3d;
    piVar2 = FUN_0080c3ac((int *)PTR_DAT_00807bec,'\x01',
                          (undefined4 *)"Failed to create RenderingContext.");
    puStack_44 = (undefined1 *)0x881d42;
    FUN_00804350((int)piVar2);
  }
  puStack_44 = (undefined1 *)0x881d50;
  FUN_00881bd8((int)local_8,*(int *)((int)local_8 + 0x20));
  piVar2 = *(int **)((int)local_8 + 0x20);
  puStack_48 = &LAB_00881d95;
  fStack_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = (float)&fStack_4c;
  if (param_3 == '\0') {
    puStack_44 = (undefined1 *)(local_18 + 5);
    FUN_0086dd74(piVar2,param_2);
  }
  else {
    puStack_44 = (undefined1 *)(local_18 + 5);
    FUN_0086de00(piVar2,param_2,*(undefined4 *)((int)local_8 + 0x104),
                 *(undefined4 *)((int)local_8 + 0x108));
  }
  *in_FS_OFFSET = fStack_4c;
  puStack_44 = (undefined1 *)0x881dba;
  FUN_0086e0fc(*(int **)((int)local_8 + 0x20));
  puStack_48 = &LAB_00881e58;
  fStack_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = (float)&fStack_4c;
  puStack_44 = (undefined1 *)(local_18 + 5);
  if (*PTR_DAT_008c3f7c == '\0') {
    puStack_44 = (undefined1 *)(local_18 + 5);
    FUN_00806798((undefined4 *)PTR_PTR_008c3c20,(int *)&local_1c);
    piVar2 = FUN_0080c3ac((int *)PTR_DAT_0086d77c,'\x01',local_1c);
    FUN_00804350((int)piVar2);
  }
  glViewport();
  FUN_00881fcc((int)local_8);
  FUN_00879a14(*(uint *)((int)local_8 + 0x110),local_18,extraout_ECX,1.0);
  glClearColor();
  *in_FS_OFFSET = local_18[0];
  FUN_0086e210(*(int **)((int)local_8 + 0x20));
  return;
}

