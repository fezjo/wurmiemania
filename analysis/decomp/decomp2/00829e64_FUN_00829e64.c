// 00829e64 FUN_00829e64 size=152

void FUN_00829e64(int param_1,HBITMAP param_2,HPALETTE param_3,undefined4 *param_4)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar3;
  undefined4 uStack_78;
  undefined1 *puStack_74;
  undefined1 *puStack_70;
  undefined4 local_60 [21];
  HPALETTE local_c;
  HPALETTE local_8;
  
  puVar2 = local_60;
  for (iVar1 = 0x15; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = *param_4;
    param_4 = param_4 + 1;
    puVar2 = puVar2 + 1;
  }
  puStack_70 = (undefined1 *)0x829e89;
  FUN_0082a534(param_1);
  local_8 = (HPALETTE)0x0;
  local_c = (HPALETTE)0x0;
  puStack_74 = &LAB_00829ef3;
  uStack_78 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_78;
  if (param_3 == DAT_008c588c) {
    puStack_70 = (undefined1 *)(local_60 + 0x17);
    local_c = param_3;
  }
  else {
    puStack_70 = (undefined1 *)(local_60 + 0x17);
    local_c = FUN_00829a60(param_3);
  }
  local_8 = FUN_008293fc(param_2,param_3,local_c,*(int *)(param_1 + 0x2c),(int)local_60);
  uVar3 = 0;
  FUN_0082a7a4(param_1,local_8,local_c,(int *)0x0,*(undefined1 *)(*(int *)(param_1 + 0x28) + 0x70),
               local_60);
  *in_FS_OFFSET = uVar3;
  return;
}

