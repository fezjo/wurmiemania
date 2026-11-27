// 0081f828 FUN_0081f828 size=327

void FUN_0081f828(int param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 uVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  int *local_c;
  undefined4 local_8;
  
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = *(undefined4 *)(param_1 + 0x20);
  local_14 = *(undefined4 *)(param_1 + 0x28);
  puStack_28 = &LAB_0081f96f;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  *(ushort *)(param_2 + 7) = *(ushort *)(param_2 + 7) | 4;
  local_c = param_2;
  local_8 = param_1;
  iVar1 = FUN_008220b0((int)param_2);
  uVar3 = extraout_ECX;
  uVar4 = extraout_EDX;
  if (-1 < iVar1 + -1) {
    iVar5 = 0;
    do {
      iVar2 = FUN_00822084((int)local_c,iVar5);
      uVar3 = extraout_ECX_00;
      uVar4 = extraout_EDX_00;
      if ((*(byte *)(iVar2 + 0x24) & 4) != 0) {
        iVar2 = FUN_00822084((int)local_c,iVar5);
        *(ushort *)(iVar2 + 0x1c) = *(ushort *)(iVar2 + 0x1c) | 4;
        uVar3 = extraout_ECX_01;
        uVar4 = extraout_EDX_01;
      }
      iVar5 = iVar5 + 1;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  if (*(int *)(local_8 + 0x30) != 0) {
    iVar1 = FUN_0081f7d8((char *)local_c[2],uVar4,uVar3,(int)register0x00000010 + -4);
    *(int *)(local_8 + 0x20) = iVar1;
  }
  if (*(short *)(local_8 + 0x42) != 0) {
    if (*(int **)(local_8 + 0x20) != (int *)0x0) {
      uVar3 = FUN_00803d10(*(int **)(local_8 + 0x20),(int)PTR_PTR_00817974);
      if ((char)uVar3 == '\0') goto LAB_0081f907;
    }
    local_18 = *(undefined4 *)(local_8 + 0x20);
    (**(code **)(local_8 + 0x40))
              (*(undefined4 *)(local_8 + 0x44),local_8,local_c,local_8 + 0x28,&local_18,local_c[2]);
    *(undefined4 *)(local_8 + 0x20) = local_18;
  }
LAB_0081f907:
  (**(code **)(*local_c + 0x24))(local_c,local_8);
  *(ushort *)(local_c + 7) = *(ushort *)(local_c + 7) & 0xfffb;
  iVar1 = FUN_008220b0((int)local_c);
  if (-1 < iVar1 + -1) {
    iVar5 = 0;
    do {
      iVar2 = FUN_00822084((int)local_c,iVar5);
      if ((*(byte *)(iVar2 + 0x24) & 4) != 0) {
        iVar2 = FUN_00822084((int)local_c,iVar5);
        *(ushort *)(iVar2 + 0x1c) = *(ushort *)(iVar2 + 0x1c) & 0xfffb;
      }
      iVar5 = iVar5 + 1;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  *in_FS_OFFSET = uStack_2c;
  *(undefined4 *)(local_8 + 0x20) = local_10;
  *(undefined4 *)(local_8 + 0x28) = local_14;
  return;
}

