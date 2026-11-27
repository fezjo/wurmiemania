// 00873e0c FUN_00873e0c size=262

void FUN_00873e0c(undefined *param_1)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  bool bVar5;
  undefined4 uStack_48;
  undefined1 *puStack_44;
  undefined1 *puStack_40;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  byte *local_18;
  int *local_14;
  uint *local_10;
  int *local_c;
  undefined4 local_8;
  
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  local_18 = (byte *)0x0;
  local_10 = (uint *)0x0;
  puStack_2c = &LAB_00873f3a;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  local_c = (int *)0x0;
  puStack_34 = (undefined1 *)0x873e3b;
  local_8 = param_1;
  cVar1 = FUN_008679d0(param_1);
  if (cVar1 != '\0') {
    iVar4 = 0;
    puStack_34 = (undefined1 *)0x873e50;
    FUN_008091f0(local_8,(int *)&local_18);
    puStack_34 = (undefined1 *)0x873e5b;
    FUN_008088f4(local_18,(int *)&local_10);
    puStack_34 = (undefined1 *)0x873e65;
    iVar2 = FUN_00805a68(DAT_008c870c);
    if (-1 < iVar2) {
      iVar2 = iVar2 + 1;
      iVar3 = 0;
      bVar5 = true;
      do {
        puStack_34 = (undefined1 *)0x873e7e;
        FUN_00804d40(*(uint **)(DAT_008c870c + iVar3 * 4),local_10);
        if (bVar5) {
          iVar4 = *(int *)(DAT_008c8710 + iVar3 * 4);
          break;
        }
        iVar3 = iVar3 + 1;
        iVar2 = iVar2 + -1;
        bVar5 = iVar2 == 0;
      } while (!bVar5);
    }
    if (iVar4 == 0) {
      puStack_34 = (undefined1 *)0x873e9a;
      iVar4 = FUN_0087085c((char *)local_10);
    }
    if (iVar4 != 0) {
      puStack_34 = (undefined1 *)0x873ea7;
      local_c = (int *)(**(code **)(iVar4 + 0x48))(iVar4,1);
      puStack_38 = &LAB_00873f05;
      uStack_3c = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_3c;
      puStack_40 = (undefined1 *)0x873ec2;
      puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
      local_14 = (int *)FUN_008678b8(local_8,0);
      puStack_44 = &LAB_00873ef4;
      uStack_48 = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_48;
      puStack_40 = (undefined1 *)((int)register0x00000010 + -4);
      (**(code **)(*local_c + 0x54))(local_c,local_14);
      *in_FS_OFFSET = uStack_48;
      puStack_40 = &DAT_00873efb;
      puStack_44 = (undefined1 *)0x873ef3;
      FUN_00803b84(local_14);
      return;
    }
  }
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_00873f41;
  puStack_2c = (undefined1 *)0x873f31;
  FUN_00804934((int *)&local_18);
  puStack_2c = (undefined1 *)0x873f39;
  FUN_00804934((int *)&local_10);
  return;
}

