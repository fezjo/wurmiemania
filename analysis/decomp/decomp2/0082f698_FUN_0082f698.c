// 0082f698 FUN_0082f698 size=433

void FUN_0082f698(int param_1,int *param_2)

{
  int iVar1;
  int *piVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  int *piVar6;
  undefined1 *puStack_90;
  undefined1 *puStack_8c;
  undefined1 *puStack_88;
  int local_78;
  int local_74;
  int local_70;
  undefined1 local_6c;
  int local_68;
  undefined1 local_64;
  undefined *local_60;
  undefined1 local_5c;
  int local_58;
  undefined1 local_54;
  int local_50;
  undefined1 local_4c;
  undefined *local_48;
  undefined1 local_44;
  int local_40;
  undefined1 local_3c;
  undefined *local_38;
  undefined1 local_34;
  undefined *local_30;
  undefined1 local_2c;
  int local_28;
  undefined1 local_24;
  int local_20 [3];
  undefined4 *local_14;
  undefined *local_10;
  int local_c;
  int *local_8;
  
  puStack_88 = (undefined1 *)(local_20 + 7);
  local_74 = 0;
  local_78 = 0;
  local_20[0] = 0;
  local_20[2] = 0;
  local_20[1] = 0;
  local_14 = (undefined4 *)0x0;
  local_c = 0;
  local_10 = (undefined *)0x0;
  puStack_8c = &LAB_0082f849;
  puStack_90 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &puStack_90;
  local_8 = param_2;
  FUN_00804fe4(0x2d,0x1b,(int *)&local_14);
  FUN_00804c40(&local_c,local_14,(undefined4 *)&DAT_0082f860);
  iVar1 = FUN_008220b0(param_1);
  if (-1 < iVar1 + -1) {
    iVar5 = 0;
    do {
      piVar2 = (int *)FUN_00822084(param_1,iVar5);
      uVar3 = FUN_00803d10(piVar2,(int)PTR_PTR_00832d68);
      if ((char)uVar3 != '\0') {
        iVar4 = FUN_00822084(param_1,iVar5);
        FUN_0083a0ac(iVar4,local_20 + 2);
        FUN_00804fe4(0x20,3,local_20 + 1);
        FUN_00804cb4((int *)&local_10,3);
      }
      iVar5 = iVar5 + 1;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  piVar2 = local_20;
  FUN_0080d800(local_10,&DAT_0082f870,0,piVar2,DAT_0082f864);
  FUN_008049cc((int *)&local_10,local_20[0]);
  local_70 = local_c;
  local_6c = 0xb;
  piVar6 = local_8;
  FUN_0083a0ac(param_1,&local_74);
  local_68 = local_74;
  local_64 = 0xb;
  local_60 = &DAT_0082f860;
  local_5c = 0xb;
  local_58 = local_c;
  local_54 = 0xb;
  FUN_0083a0ac(*(int *)(param_1 + 0x2f8),&local_78);
  local_50 = local_78;
  local_4c = 0xb;
  local_48 = &DAT_0082f860;
  local_44 = 0xb;
  local_40 = local_c;
  local_3c = 0xb;
  local_38 = local_10;
  local_34 = 0xb;
  local_30 = &DAT_0082f860;
  local_2c = 0xb;
  local_28 = local_c;
  local_24 = 0xb;
  FUN_008099e0((byte *)"%s%s%s%s%s%s%s%s%s%s",&local_70,9,piVar6);
  *in_FS_OFFSET = piVar2;
  puStack_90 = &LAB_0082f850;
  FUN_00804958(&local_78,2);
  FUN_00804958(local_20,2);
  FUN_00804934(local_20 + 2);
  FUN_00804958((int *)&local_14,3);
  return;
}

