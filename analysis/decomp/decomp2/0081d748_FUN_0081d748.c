// 0081d748 FUN_0081d748 size=504

void FUN_0081d748(int *param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  uint extraout_ECX;
  uint extraout_ECX_00;
  undefined1 *extraout_ECX_01;
  int *piVar5;
  int *piVar6;
  undefined4 extraout_ECX_02;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined4 *in_FS_OFFSET;
  int *piVar7;
  undefined4 uStack_5c;
  undefined1 *puStack_58;
  undefined4 uStack_50;
  undefined1 *puStack_4c;
  undefined1 *puStack_48;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined4 local_24;
  int local_20 [2];
  int *local_18;
  int *local_14;
  byte local_d;
  int *local_c;
  int local_8;
  
  puStack_3c = (undefined1 *)(local_20 + 7);
  piVar7 = local_20 + 7;
  piVar6 = local_20 + 7;
  local_20[1] = 0;
  local_20[0] = 0;
  local_8 = 0;
  puStack_40 = &LAB_0081d969;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  puStack_48 = (undefined1 *)0x81d77e;
  local_14 = param_2;
  local_c = param_1;
  (**(code **)(*param_1 + 0x24))(param_1,&local_d,&local_24);
  puStack_48 = (undefined1 *)0x81d789;
  FUN_0081e9f4((int)local_c,local_20 + 1,extraout_ECX);
  puStack_48 = (undefined1 *)0x81d794;
  FUN_0081e9f4((int)local_c,local_20,extraout_ECX_00);
  iVar1 = local_c[0xb];
  iVar2 = local_c[7];
  puStack_4c = &LAB_0081d939;
  uStack_50 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_50;
  local_18 = local_14;
  piVar5 = (int *)extraout_ECX_01;
  uVar3 = extraout_EDX;
  puStack_48 = (undefined1 *)(local_20 + 7);
  if (local_14 == (int *)0x0) {
    if ((local_d & 1) == 0) {
      puStack_58 = (undefined1 *)0x81d7d5;
      piVar5 = local_20 + 7;
      puStack_48 = (undefined1 *)(local_20 + 7);
      FUN_0081d4f4(0,extraout_EDX,(int)extraout_ECX_01,(int)(local_20 + 7));
      uVar3 = extraout_EDX_01;
    }
    else {
      puStack_58 = (undefined1 *)0x81d7cc;
      piVar5 = local_20 + 7;
      puStack_48 = (undefined1 *)(local_20 + 7);
      FUN_0081d6a4(0,extraout_EDX,(int)extraout_ECX_01,(int)(local_20 + 7));
      uVar3 = extraout_EDX_00;
    }
  }
  if (local_18 != (int *)0x0) {
    puStack_58 = &LAB_0081d8f7;
    uStack_5c = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_5c;
    FUN_0081d394((int)local_18,uVar3,piVar5,(int)(local_20 + 7));
    *(ushort *)(local_18 + 7) = *(ushort *)(local_18 + 7) | 1;
    uVar3 = FUN_0081d40c(DAT_0081d97c,'\x01',piVar7,(int)(local_20 + 7));
    if ((local_d & 1) == 0) {
      piVar5 = local_20 + 7;
      FUN_0081d604(uVar3,extraout_EDX_02,piVar6,(int)(local_20 + 7));
      piVar6 = piVar5;
    }
    if (local_18 == (int *)0x0) {
      *in_FS_OFFSET = uStack_5c;
      FUN_008043fc();
      *in_FS_OFFSET = uStack_44;
      puStack_3c = &LAB_0081d970;
      puStack_40 = (undefined1 *)0x81d95a;
      FUN_00804958(local_20,2);
      puStack_40 = (undefined1 *)0x81d968;
      FUN_00805c28(&local_8,(int)PTR_DAT_0081d334);
      return;
    }
    if ((*(byte *)((int)local_18 + 0x1d) & 2) != 0) {
      local_c[7] = (int)local_18;
    }
    *(ushort *)(local_18 + 7) = *(ushort *)(local_18 + 7) | 2;
    FUN_0081d40c(DAT_0081d980,'\x01',piVar6,(int)(local_20 + 7));
    (**(code **)(*local_18 + 0x14))(local_18,local_c);
    *(ushort *)(local_18 + 7) = *(ushort *)(local_18 + 7) & 0xfffd;
    FUN_0081d40c(DAT_0081d980,'\0',extraout_ECX_02,(int)(local_20 + 7));
    if ((local_d & 2) != 0) {
      FUN_00803d80((int *)local_c[0xb],local_18,local_24);
    }
    if (((local_d & 1) == 0) && ((*(byte *)((int)local_18 + 0x1d) & 2) == 0)) {
      FUN_0081d358();
      FUN_00819188((int *)local_c[0xd],(int)local_18);
    }
    else {
      iVar4 = FUN_00819390(local_c[0xd],(int)local_18);
      if (iVar4 < 0) {
        FUN_0081d358();
        FUN_00819188((int *)local_c[0xd],(int)local_18);
      }
    }
    *in_FS_OFFSET = uStack_5c;
  }
  *in_FS_OFFSET = uStack_50;
  local_c[0xb] = iVar1;
  local_c[7] = iVar2;
  return;
}

