// 0086f80c FUN_0086f80c size=250

void FUN_0086f80c(int param_1,int param_2)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  undefined4 extraout_ECX;
  uint extraout_ECX_00;
  uint extraout_ECX_01;
  uint uVar5;
  uint extraout_ECX_02;
  uint extraout_ECX_03;
  undefined4 extraout_EDX;
  undefined4 uVar6;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  int local_14;
  uint *local_10;
  int *local_c;
  undefined4 local_8;
  
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  local_14 = 0;
  local_10 = (uint *)0x0;
  puStack_28 = &LAB_0086f937;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  puStack_30 = (undefined1 *)0x86f838;
  local_8 = param_1;
  FUN_0086fb7c(param_1);
  puStack_30 = (undefined1 *)0x86f844;
  local_c = (int *)FUN_00803b54((int *)PTR_PTR_008169f4,'\x01',extraout_ECX);
  puStack_34 = &LAB_0086f906;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  iVar2 = FUN_0081dce0(param_2,0,extraout_ECX_00);
  uVar5 = extraout_ECX_01;
  uVar6 = extraout_EDX;
  if (0 < iVar2) {
    do {
      cVar1 = FUN_0081d170(param_2,uVar6,uVar5);
      if ((cVar1 == '\x06') || (cVar1 == '\f')) {
        FUN_0081ea30(param_2,(int *)&local_10);
        iVar3 = FUN_0086f0c0(local_10);
        if (iVar3 == 0) {
          FUN_00804cb4(&local_14,3);
          FUN_00804914(local_14);
        }
        FUN_00819188(local_c,iVar3);
      }
      else {
        iVar3 = FUN_0081dce0(param_2,extraout_EDX_00,extraout_ECX_02);
        iVar3 = FUN_00819334(local_c,iVar3);
      }
      piVar4 = (int *)(**(code **)(iVar3 + 0x18))(iVar3,1,local_8);
      (**(code **)(*piVar4 + 0x14))(piVar4,param_2);
      iVar2 = iVar2 + -1;
      uVar5 = extraout_ECX_03;
      uVar6 = extraout_EDX_01;
    } while (iVar2 != 0);
  }
  *in_FS_OFFSET = uStack_38;
  puStack_30 = &LAB_0086f90d;
  puStack_34 = (undefined1 *)0x86f905;
  FUN_00803b84(local_c);
  return;
}

