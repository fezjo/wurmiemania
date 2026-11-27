// 008182ec FUN_008182ec size=131

void FUN_008182ec(void)

{
  int iVar1;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 uVar2;
  byte **ppbVar3;
  undefined1 *puStack_11c;
  undefined1 *puStack_118;
  undefined1 *puStack_114;
  byte *local_110;
  byte local_10c [256];
  byte *local_c;
  undefined1 local_8;
  undefined1 auStack_7 [3];
  
  puStack_114 = auStack_7 + 3;
  local_110 = (byte *)0x0;
  puStack_118 = &LAB_0081836f;
  puStack_11c = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &puStack_11c;
  FUN_00803ad4(*(int *)(in_stack_00000004 + -4),local_10c);
  local_c = local_10c;
  local_8 = 4;
  ppbVar3 = &local_c;
  uVar2 = 0;
  FUN_00806798((undefined4 *)PTR_PTR_008c405c,(int *)&local_110);
  iVar1 = FUN_0080c3e8((int)PTR_DAT_008165b0,'\x01',local_110,uVar2,ppbVar3);
  FUN_00804350(iVar1);
  *in_FS_OFFSET = uVar2;
  puStack_11c = &LAB_00818376;
  FUN_00804934((int *)&local_110);
  return;
}

