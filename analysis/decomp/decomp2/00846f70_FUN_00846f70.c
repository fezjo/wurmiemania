// 00846f70 FUN_00846f70 size=147

void FUN_00846f70(int *param_1)

{
  bool bVar1;
  HIMAGELIST p_Var2;
  int *piVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined4 local_8;
  
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (undefined4 *)0x0;
  puStack_18 = &LAB_00847003;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  p_Var2 = ImageList_Create(param_1[0xd],param_1[0xc],
                            *(uint *)(&DAT_008c2c5c + (uint)*(byte *)((int)param_1 + 0x41) * 4) |
                            0xfe,param_1[0xe],param_1[0xe]);
  param_1[0xf] = (int)p_Var2;
  bVar1 = FUN_00846d98((int)param_1);
  if (!bVar1) {
    FUN_00806798((undefined4 *)PTR_PTR_008c3ed4,&local_8);
    piVar3 = FUN_0080c3ac((int *)PTR_DAT_00816994,'\x01',local_8);
    FUN_00804350((int)piVar3);
  }
  if (param_1[0x11] != 0x1fffffff) {
    FUN_00847198(param_1,param_1[0x11]);
  }
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_0084700a;
  puStack_18 = (undefined1 *)0x847002;
  FUN_00804934(&local_8);
  return;
}

