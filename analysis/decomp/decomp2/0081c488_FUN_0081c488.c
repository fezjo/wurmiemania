// 0081c488 FUN_0081c488 size=99

void FUN_0081c488(void)

{
  int iVar1;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 uVar2;
  undefined4 *puVar3;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  byte *local_10;
  undefined4 local_c;
  undefined1 local_8;
  undefined1 auStack_7 [3];
  
  puStack_14 = auStack_7 + 3;
  local_10 = (byte *)0x0;
  puStack_18 = &LAB_0081c4eb;
  puStack_1c = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &puStack_1c;
  local_c = *(undefined4 *)(in_stack_00000004 + -4);
  local_8 = 6;
  puVar3 = &local_c;
  uVar2 = 0;
  FUN_00806798((undefined4 *)PTR_PTR_008c3d90,(int *)&local_10);
  iVar1 = FUN_0080c3e8((int)PTR_DAT_00816770,'\x01',local_10,uVar2,puVar3);
  FUN_00804350(iVar1);
  *in_FS_OFFSET = uVar2;
  puStack_1c = &LAB_0081c4f2;
  FUN_00804934((int *)&local_10);
  return;
}

