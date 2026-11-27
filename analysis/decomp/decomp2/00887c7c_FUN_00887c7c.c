// 00887c7c FUN_00887c7c size=375

void FUN_00887c7c(int *param_1,int *param_2,char param_3,byte param_4)

{
  undefined1 *puVar1;
  byte *pbVar2;
  char cVar3;
  int *piVar4;
  uint *in_FS_OFFSET;
  uint uStack_13c;
  undefined1 *puStack_138;
  undefined1 *puStack_134;
  undefined4 uStack_130;
  uint uVar5;
  uint uStack_128;
  undefined1 *puStack_124;
  undefined1 *puStack_120;
  byte local_114 [256];
  undefined4 *local_14;
  int local_10;
  int *local_c;
  undefined4 local_8;
  
  puStack_120 = local_114 + 0x110;
  local_10 = 0;
  local_14 = (undefined4 *)0x0;
  puStack_124 = &LAB_00887dfa;
  uStack_128 = *in_FS_OFFSET;
  *in_FS_OFFSET = (uint)&uStack_128;
  pbVar2 = local_114 + 0x110;
  local_c = param_2;
  local_8 = param_1;
  if (*(short *)((int)param_1 + 0xb2) != 0) {
    uVar5 = 0x887cc7;
    cVar3 = (*(code *)param_1[0x2c])(param_1[0x2d],param_1,param_2);
    pbVar2 = puStack_120;
    if (cVar3 == '\0') goto LAB_00887ddf;
  }
  puStack_120 = pbVar2;
  piVar4 = local_8;
  if ((*(char *)((int)local_8 + 0xa9) == '\0') || (piVar4 = local_c, (char)local_c[0x3f] != '\0')) {
    uVar5 = CONCAT31((int3)((uint)piVar4 >> 8),param_4);
    uStack_130 = 0x887ddf;
    FUN_0087ffe8(local_8,(int)local_c,param_3,param_4);
  }
  else {
    if (((int *)local_8[0x2b])[2] == 0) {
      FUN_0086e3d4((int *)local_8[0x2b]);
      if (*(int *)(local_8[0x2b] + 8) == 0) {
        FUN_00803ad4(*local_8,local_114);
        FUN_00804b98((int *)&local_14,local_114);
        FUN_00804c40(&local_10,(undefined4 *)"Handle=0 for ",local_14);
        FUN_00804914(local_10);
      }
      uStack_130 = *(undefined4 *)(local_8[0x2b] + 8);
      puStack_134 = (undefined1 *)0x887d6d;
      glNewList();
      *(undefined1 *)(local_c + 0x3f) = 1;
      puStack_138 = &LAB_00887db3;
      uStack_13c = *in_FS_OFFSET;
      *in_FS_OFFSET = (uint)&uStack_13c;
      uVar5 = (uint)param_4;
      puStack_134 = local_114 + 0x110;
      FUN_0087ffe8(local_8,(int)local_c,param_3,param_4);
      puVar1 = puStack_138;
      *in_FS_OFFSET = uVar5;
      puStack_138 = (undefined1 *)0x887dba;
      *(undefined1 *)(local_c + 0x3f) = 0;
      uStack_13c = 0x887db2;
      glEndList(local_c,uVar5,puVar1);
      return;
    }
    uVar5 = *(uint *)(local_8[0x2b] + 8);
    uStack_130 = 0x887dcc;
    glCallList();
  }
LAB_00887ddf:
  *in_FS_OFFSET = uVar5;
  puStack_124 = &LAB_00887e01;
  uStack_128 = 0x887df9;
  FUN_00804958((int *)&local_14,2);
  return;
}

