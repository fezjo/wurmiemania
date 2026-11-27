// 0081cd50 FUN_0081cd50 size=200

void FUN_0081cd50(int param_1,char *param_2)

{
  undefined4 uVar1;
  uint uVar2;
  uint extraout_ECX;
  uint extraout_ECX_00;
  uint extraout_ECX_01;
  uint uVar3;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 *in_FS_OFFSET;
  code *in_stack_0000000c;
  undefined4 in_stack_00000010;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  uint local_10;
  int *local_c;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)0x81cd69;
  local_8 = param_1;
  uVar1 = FUN_008089d4(param_2,*(char **)(param_1 + 0x70));
  if (((char)uVar1 == '\0') || (in_stack_0000000c._2_2_ == 0)) {
    return;
  }
  puStack_18 = (undefined1 *)0x81cd84;
  uVar2 = FUN_0081ebd0(local_8,extraout_EDX,extraout_ECX);
  uVar3 = extraout_ECX_00;
  if ((char)uVar2 != '\n') {
    *(int *)(local_8 + 0x10) = *(int *)(local_8 + 0x10) + -1;
    puStack_18 = (undefined1 *)0x81cd96;
    FUN_0081ece0(local_8,extraout_EDX_00,extraout_ECX_00);
    *(undefined1 *)(local_8 + 0x78) = 1;
    puStack_18 = (undefined1 *)0x81cda2;
    FUN_0081cc6c();
    uVar3 = extraout_ECX_01;
  }
  puStack_18 = (undefined1 *)0x81cdae;
  local_c = (int *)FUN_00803b54((int *)PTR_PTR_00817348,'\x01',uVar3);
  puStack_1c = &LAB_0081ce11;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_0081d194(local_8,&local_10,4);
  (**(code **)(*local_c + 4))(local_c,local_10);
  FUN_0081d194(local_8,(undefined4 *)local_c[1],local_10);
  *(undefined1 *)(local_8 + 0x78) = 1;
  (*in_stack_0000000c)(in_stack_00000010,local_c);
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &DAT_0081ce18;
  puStack_1c = (undefined1 *)0x81ce10;
  FUN_00803b84(local_c);
  return;
}

