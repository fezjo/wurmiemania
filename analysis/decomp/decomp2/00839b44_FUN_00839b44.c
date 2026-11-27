// 00839b44 FUN_00839b44 size=129

void FUN_00839b44(int param_1,int *param_2)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_ffffffd4;
  undefined4 *puVar3;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  byte *local_10;
  undefined4 local_c;
  undefined1 local_8;
  undefined1 auStack_7 [3];
  
  puStack_1c = auStack_7 + 3;
  local_10 = (byte *)0x0;
  puStack_20 = &LAB_00839bc5;
  puStack_24 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &puStack_24;
  puVar1 = auStack_7 + 3;
  if (*(int *)(param_1 + 0x30) == 0) {
    local_c = *(undefined4 *)(param_1 + 8);
    local_8 = 0xb;
    puVar3 = &local_c;
    in_stack_ffffffd4 = 0;
    FUN_00806798((undefined4 *)PTR_PTR_008c3f14,(int *)&local_10);
    iVar2 = FUN_0080c3e8((int)PTR_DAT_00816994,'\x01',local_10,in_stack_ffffffd4,puVar3);
    FUN_00804350(iVar2);
    puVar1 = puStack_1c;
  }
  puStack_1c = puVar1;
  (**(code **)(**(int **)(param_1 + 0x30) + 0x40))(*(int **)(param_1 + 0x30),param_2);
  *param_2 = *param_2 + *(int *)(param_1 + 0x40);
  param_2[1] = param_2[1] + *(int *)(param_1 + 0x44);
  *in_FS_OFFSET = in_stack_ffffffd4;
  puStack_24 = &LAB_00839bcc;
  FUN_00804934((int *)&local_10);
  return;
}

