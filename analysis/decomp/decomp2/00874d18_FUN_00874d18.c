// 00874d18 FUN_00874d18 size=228

void FUN_00874d18(int param_1,int param_2)

{
  undefined4 uVar1;
  int *piVar2;
  int *piVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 uVar6;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  byte *local_14;
  int local_10;
  undefined1 local_c;
  undefined4 local_8;
  
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  local_14 = (byte *)0x0;
  local_8 = (undefined *)0x0;
  puStack_28 = &LAB_00874dfc;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  FUN_008049cc(&local_8,param_2);
  if (*(short *)(param_1 + 0x22) != 0) {
    (**(code **)(param_1 + 0x20))(*(undefined4 *)(param_1 + 0x24),param_1,&local_8);
  }
  uVar1 = FUN_00867894();
  if ((char)uVar1 == '\0') {
    uVar4 = FUN_00809110(local_8);
    uVar1 = extraout_ECX_00;
    uVar6 = extraout_EDX_00;
    if ((char)uVar4 != '\0') {
      piVar2 = (int *)FUN_00874c5c(param_1,extraout_EDX_00,extraout_ECX_00);
      FUN_00827d18(piVar2,local_8);
      goto LAB_00874dde;
    }
  }
  else {
    piVar2 = (int *)FUN_00873e0c(local_8);
    uVar1 = extraout_ECX;
    uVar6 = extraout_EDX;
    if (piVar2 != (int *)0x0) {
      piVar3 = (int *)FUN_00874c5c(param_1,extraout_EDX,extraout_ECX);
      FUN_00827c68(piVar3,piVar2);
      FUN_00803b84(piVar2);
      goto LAB_00874dde;
    }
  }
  piVar2 = (int *)FUN_00874c5c(param_1,uVar6,uVar1);
  FUN_00827c68(piVar2,(undefined4 *)0x0);
  local_c = 0xb;
  piVar2 = &local_10;
  uVar1 = 0;
  local_10 = param_2;
  FUN_00806798((undefined4 *)PTR_PTR_008c3fc0,(int *)&local_14);
  iVar5 = FUN_0080c3e8((int)PTR_DAT_00873cc0,'\x01',local_14,uVar1,piVar2);
  FUN_00804350(iVar5);
LAB_00874dde:
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &LAB_00874e03;
  puStack_28 = (undefined1 *)0x874df3;
  FUN_00804934((int *)&local_14);
  puStack_28 = (undefined1 *)0x874dfb;
  FUN_00804934(&local_8);
  return;
}

