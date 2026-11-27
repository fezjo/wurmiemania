// 00851e44 FUN_00851e44 size=294

void FUN_00851e44(int *param_1,char param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  char cVar2;
  undefined *puVar3;
  int iVar4;
  undefined4 extraout_ECX;
  undefined1 extraout_DL;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_fffffea4;
  byte **ppbVar5;
  undefined4 uStack_154;
  undefined1 *puStack_150;
  undefined1 *puStack_14c;
  undefined4 uStack_148;
  undefined4 uStack_144;
  undefined1 *puStack_140;
  undefined1 *puStack_13c;
  undefined4 uStack_138;
  undefined1 *puStack_134;
  undefined1 *puStack_130;
  undefined4 in_stack_fffffed4;
  undefined4 in_stack_fffffed8;
  byte *local_118;
  byte local_114 [256];
  byte *local_14;
  undefined1 local_10;
  undefined1 local_9;
  undefined4 local_8;
  
  local_118 = (byte *)0x0;
  local_9 = 0;
  if (param_2 != '\0') {
    puStack_130 = (undefined1 *)0x851e62;
    param_1 = (int *)FUN_00803ee8((int)param_1,param_2,param_3,in_stack_fffffed4,in_stack_fffffed8);
    param_3 = extraout_ECX;
    local_9 = extraout_DL;
  }
  puStack_134 = &LAB_00851fa8;
  uStack_138 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_138;
  puStack_13c = (undefined1 *)0x851e84;
  puStack_130 = local_114 + 0x110;
  local_8 = param_1;
  (**(code **)(**(int **)PTR_DAT_008c40c0 + 0x14))();
  puStack_140 = &LAB_00851f88;
  uStack_144 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_144;
  uStack_148 = 0;
  puStack_14c = (undefined1 *)0x851ea3;
  puStack_13c = local_114 + 0x110;
  (**(code **)(*local_8 + 0xe0))(local_8,0,param_3);
  puStack_14c = (undefined1 *)0x851eab;
  puVar3 = (undefined *)FUN_00803acc(local_8);
  puVar1 = puStack_140;
  if ((puVar3 == PTR_PTR_0084f3b0) || ((*(byte *)(local_8 + 7) & 0x10) != 0)) {
    *in_FS_OFFSET = uStack_148;
    puStack_140 = &LAB_00851f8f;
    iVar4 = **(int **)PTR_DAT_008c40c0;
    uStack_144 = 0x851f87;
    (**(code **)(iVar4 + 0x18))(*(int **)PTR_DAT_008c40c0,iVar4,puVar1);
    return;
  }
  *(byte *)(local_8 + 0xbd) = *(byte *)(local_8 + 0xbd) | 1;
  puStack_150 = &LAB_00851f50;
  uStack_154 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_154;
  puStack_14c = local_114 + 0x110;
  cVar2 = FUN_00818f18(local_8,PTR_PTR_0084f3b0);
  if (cVar2 == '\0') {
    FUN_00803ad4(*local_8,local_114);
    local_14 = local_114;
    local_10 = 4;
    ppbVar5 = &local_14;
    in_stack_fffffea4 = 0;
    FUN_00806798((undefined4 *)PTR_PTR_008c3d90,(int *)&local_118);
    iVar4 = FUN_0080c3e8((int)PTR_DAT_00816770,'\x01',local_118,in_stack_fffffea4,ppbVar5);
    FUN_00804350(iVar4);
  }
  *in_FS_OFFSET = in_stack_fffffea4;
  *(byte *)(local_8 + 0xbd) = *(byte *)(local_8 + 0xbd) & 0xfe;
  return;
}

