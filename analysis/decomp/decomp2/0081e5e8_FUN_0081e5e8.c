// 0081e5e8 FUN_0081e5e8 size=575

void FUN_0081e5e8(int *param_1,int *param_2)

{
  int iVar1;
  LPVOID pvVar2;
  int *piVar3;
  uint extraout_ECX;
  uint extraout_ECX_00;
  uint extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_80;
  undefined1 *puStack_7c;
  undefined1 *puStack_78;
  undefined4 uStack_74;
  undefined1 *puStack_70;
  undefined1 *puStack_6c;
  char cVar4;
  undefined4 uStack_64;
  undefined1 *puStack_60;
  undefined1 *puStack_5c;
  undefined4 uStack_58;
  undefined1 *puStack_54;
  undefined1 *puStack_50;
  undefined4 uStack_4c;
  undefined1 *puStack_48;
  undefined1 *puStack_44;
  undefined4 *local_34;
  int local_30 [6];
  undefined1 local_15;
  int local_14;
  int *local_10;
  int *local_c;
  int *local_8;
  
  puStack_44 = (undefined1 *)(local_30 + 0xb);
  local_30[0] = 0;
  local_34 = (undefined4 *)0x0;
  local_30[1] = 0;
  local_30[2] = 0;
  local_30[3] = 0;
  local_30[4] = 0;
  puStack_48 = &LAB_0081e903;
  uStack_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_4c;
  puStack_50 = (undefined1 *)0x81e621;
  local_c = param_2;
  local_8 = param_1;
  FUN_0081e9d0((int)param_1,param_2,0);
  local_10 = (int *)0x0;
  puStack_50 = (undefined1 *)0x81e630;
  (**(code **)(*DAT_008c5848 + 0x14))();
  puStack_54 = &LAB_0081e8e1;
  uStack_58 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_58;
  puStack_60 = &LAB_0081e8a2;
  uStack_64 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_64;
  puStack_5c = (undefined1 *)(local_30 + 0xb);
  puStack_50 = (undefined1 *)(local_30 + 0xb);
  (**(code **)(*local_8 + 0x24))(local_8,&local_15,&local_14);
  if (local_c == (int *)0x0) {
    FUN_0081e9f4((int)local_8,local_30 + 4,extraout_ECX);
    iVar1 = FUN_00818808(local_30[4]);
    local_10 = (int *)(**(code **)(iVar1 + 0x2c))(iVar1,1,0);
    FUN_0081e9f4((int)local_8,local_30 + 3,extraout_ECX_00);
    (**(code **)(*local_10 + 0x18))(local_10,local_30[3]);
  }
  else {
    local_10 = local_c;
    FUN_0081e9f4((int)local_8,local_30 + 2,extraout_ECX);
    if ((*(byte *)(local_10 + 7) & 0x10) == 0) {
      *(ushort *)(local_10 + 7) = *(ushort *)(local_10 + 7) | 1;
      *(ushort *)(local_10 + 7) = *(ushort *)(local_10 + 7) | 2;
      FUN_0081e9f4((int)local_8,(int *)&local_34,extraout_ECX_01);
      FUN_0081e588(local_34,local_30);
      (**(code **)(*local_10 + 0x18))(local_10,local_30[0]);
    }
    else {
      FUN_0081e9f4((int)local_8,local_30 + 1,extraout_ECX_01);
    }
  }
  local_8[6] = (int)local_10;
  cVar4 = '\x01';
  puStack_6c = (undefined1 *)0x81e700;
  iVar1 = FUN_00803acc(local_10);
  puStack_6c = (undefined1 *)0x81e70e;
  iVar1 = FUN_00818558((int *)PTR_DAT_00817660,'\x01',iVar1,cVar4);
  local_8[0x1d] = iVar1;
  puStack_70 = &LAB_0081e847;
  uStack_74 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_74;
  local_8[7] = (int)local_10;
  puStack_78 = (undefined1 *)0x81e730;
  puStack_6c = (undefined1 *)(local_30 + 0xb);
  pvVar2 = FUN_00806a04();
  local_30[5] = *(int *)((int)pvVar2 + 8);
  if (local_30[5] == 0) {
    puStack_78 = (undefined1 *)0x81e756;
    iVar1 = FUN_00803b54((int *)PTR_PTR_008169f4,'\x01',extraout_ECX_02);
    local_8[0xd] = iVar1;
  }
  else {
    local_8[0xd] = local_30[5];
  }
  puStack_7c = &LAB_0081e827;
  uStack_80 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_80;
  puStack_78 = (undefined1 *)(local_30 + 0xb);
  iVar1 = FUN_00819390(local_8[0xd],local_8[6]);
  if (iVar1 < 0) {
    FUN_00819188((int *)local_8[0xd],local_8[6]);
  }
  local_8[10] = local_8[6];
  *(ushort *)(local_8[6] + 0x1c) = *(ushort *)(local_8[6] + 0x1c) | 1;
  *(ushort *)(local_8[6] + 0x1c) = *(ushort *)(local_8[6] + 0x1c) | 2;
  (**(code **)(*(int *)local_8[6] + 0x14))((int *)local_8[6],local_8);
  *(ushort *)(local_8[6] + 0x1c) = *(ushort *)(local_8[6] + 0x1c) & 0xfffd;
  if ((local_30[5] == 0) && (iVar1 = *(int *)(local_8[0xd] + 8), -1 < iVar1 + -1)) {
    local_14 = 0;
    do {
      piVar3 = (int *)FUN_00819334((undefined4 *)local_8[0xd],local_14);
      (**(code **)(*piVar3 + 0xc))();
      local_14 = local_14 + 1;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  *in_FS_OFFSET = uStack_80;
  puStack_78 = &LAB_0081e82e;
  if (local_30[5] == 0) {
    puStack_7c = (undefined1 *)0x81e81e;
    FUN_00803b84((int *)local_8[0xd]);
  }
  local_8[0xd] = 0;
  return;
}

