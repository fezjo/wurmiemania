// 00847aa4 FUN_00847aa4 size=586

void FUN_00847aa4(int *param_1,int *param_2)

{
  int iVar1;
  int *piVar2;
  int *piVar3;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  undefined4 extraout_ECX_04;
  undefined4 extraout_ECX_05;
  undefined4 extraout_ECX_06;
  undefined4 extraout_ECX_07;
  undefined4 extraout_ECX_08;
  undefined4 extraout_ECX_09;
  int iVar4;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined4 extraout_EDX_03;
  undefined4 extraout_EDX_04;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  int *piVar6;
  undefined4 uStack_74;
  undefined4 uStack_68;
  undefined4 uStack_5c;
  undefined1 *puStack_58;
  undefined1 *puStack_54;
  int local_44 [4];
  int local_34 [4];
  int local_24;
  int local_20;
  int local_1c;
  int *local_18;
  int *local_14;
  int *local_10;
  int *local_c;
  int *local_8;
  
  puStack_54 = (undefined1 *)0x847ac1;
  local_8 = param_1;
  FUN_0081ba78(param_2,&local_1c,4);
  puStack_54 = (undefined1 *)0x847ad0;
  FUN_0081ba78(param_2,&local_20,4);
  puStack_54 = (undefined1 *)0x847adc;
  local_c = FUN_00829cd0((int *)PTR_PTR_00823e9c,'\x01',extraout_ECX);
  puStack_58 = &LAB_00847d28;
  uStack_5c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_5c;
  puStack_54 = (undefined1 *)(local_34 + 0xc);
  iVar1 = FUN_0081b84c(param_2);
  (**(code **)(*local_c + 0x54))(local_c,param_2);
  iVar4 = local_1c + iVar1 >> 0x1f;
  uStack_68 = 0x847b0f;
  FUN_0081b86c(param_2,iVar4,extraout_ECX_00,local_1c + iVar1,iVar4);
  local_14 = FUN_00829cd0((int *)PTR_PTR_00823e9c,'\x01',extraout_ECX_01);
  uStack_68 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_68;
  (**(code **)(*local_14 + 0x54))(local_14,param_2);
  local_10 = FUN_00829cd0((int *)PTR_PTR_00823e9c,'\x01',extraout_ECX_02);
  (**(code **)(*local_10 + 0x40))(local_10,local_8[0xd]);
  (**(code **)(*local_10 + 0x34))(local_10,local_8[0xc]);
  local_18 = FUN_00829cd0((int *)PTR_PTR_00823e9c,'\x01',extraout_ECX_03);
  FUN_0082b0f4(local_18,CONCAT31((int3)((uint)extraout_EDX >> 8),1),extraout_ECX_04);
  (**(code **)(*local_18 + 0x40))(local_18,local_8[0xd]);
  (**(code **)(*local_18 + 0x34))(local_18,local_8[0xc]);
  uStack_74 = 0x847bb0;
  FUN_00817c74(0,0,local_8[0xd],local_34,local_8[0xc]);
  FUN_008480d0((int)local_8);
  uStack_74 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_74;
  iVar1 = (**(code **)(*local_c + 0x20))();
  if (-1 < iVar1 / local_8[0xc] + -1) {
    iVar4 = 0;
    local_24 = iVar1 / local_8[0xc];
    do {
      if (local_20 == 0) break;
      iVar1 = (**(code **)(*local_c + 0x2c))();
      iVar1 = iVar1 / local_8[0xd];
      if (-1 < iVar1 + -1) {
        iVar5 = 0;
        do {
          if (local_20 == 0) break;
          FUN_00817c9c(local_8[0xd] * iVar5,local_8[0xc] * iVar4,local_8[0xd],local_44,local_8[0xc])
          ;
          piVar6 = local_44;
          piVar2 = (int *)FUN_0082a298(local_c,extraout_EDX_00,extraout_ECX_05);
          piVar3 = (int *)FUN_0082a298(local_10,extraout_EDX_01,extraout_ECX_06);
          FUN_00825884(piVar3,local_34,piVar2,piVar6);
          FUN_00817c9c(local_8[0xd] * iVar5,local_8[0xc] * iVar4,local_8[0xd],local_44,local_8[0xc])
          ;
          piVar6 = local_44;
          piVar2 = (int *)FUN_0082a298(local_14,extraout_EDX_02,extraout_ECX_07);
          piVar3 = (int *)FUN_0082a298(local_18,extraout_EDX_03,extraout_ECX_08);
          FUN_00825884(piVar3,local_34,piVar2,piVar6);
          FUN_00847010(local_8,local_10,local_18);
          local_20 = local_20 + -1;
          iVar5 = iVar5 + 1;
          iVar1 = iVar1 + -1;
        } while (iVar1 != 0);
      }
      iVar4 = iVar4 + 1;
      local_24 = local_24 + -1;
    } while (local_24 != 0);
  }
  *in_FS_OFFSET = uStack_74;
  FUN_00803b84(local_10);
  FUN_00803b84(local_18);
  FUN_008480d4(local_8,extraout_EDX_04,extraout_ECX_09);
  return;
}

