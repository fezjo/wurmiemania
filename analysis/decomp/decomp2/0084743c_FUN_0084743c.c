// 0084743c FUN_0084743c size=351

void FUN_0084743c(int *param_1,HIMAGELIST param_2,int param_3)

{
  int iVar1;
  HDC pHVar2;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  undefined4 extraout_ECX_04;
  undefined4 uVar3;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined4 uVar4;
  int i;
  undefined4 *in_FS_OFFSET;
  int iVar5;
  int iVar6;
  UINT UVar7;
  undefined4 uStack_5c;
  undefined1 *puStack_58;
  undefined1 *puStack_54;
  undefined4 uStack_50;
  undefined1 *puStack_4c;
  undefined1 *puStack_48;
  undefined4 uStack_44;
  RECT local_2c;
  int *local_1c;
  int *local_18;
  int *local_14;
  int *local_10;
  HIMAGELIST local_c;
  undefined4 local_8;
  
  uStack_44 = 0x847467;
  local_c = param_2;
  local_8 = param_1;
  FUN_00817c74(0,0,param_1[0xd],&local_2c.left,param_1[0xc]);
  FUN_008480d0((int)local_8);
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  puStack_48 = (undefined1 *)0x847489;
  local_10 = FUN_00829cd0((int *)PTR_PTR_00823e9c,'\x01',extraout_ECX);
  puStack_4c = &LAB_008475b8;
  uStack_50 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_50;
  puStack_54 = (undefined1 *)0x8474a8;
  puStack_48 = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(*local_10 + 0x34))(local_10,local_8[0xc]);
  puStack_54 = (undefined1 *)0x8474b6;
  (**(code **)(*local_10 + 0x40))(local_10,local_8[0xd]);
  puStack_54 = (undefined1 *)0x8474c2;
  local_14 = FUN_00829cd0((int *)PTR_PTR_00823e9c,'\x01',extraout_ECX_00);
  puStack_58 = &LAB_0084759b;
  uStack_5c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_5c;
  puStack_54 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_0082b0f4(local_14,CONCAT31((int3)((uint)extraout_EDX >> 8),1),extraout_ECX_01);
  (**(code **)(*local_14 + 0x34))(local_14,local_8[0xc]);
  (**(code **)(*local_14 + 0x40))(local_14,local_8[0xd]);
  iVar1 = ImageList_GetImageCount(local_c);
  if (-1 < iVar1 + -1) {
    i = 0;
    uVar3 = extraout_ECX_02;
    uVar4 = extraout_EDX_00;
    do {
      if ((param_3 == -1) || (i == param_3)) {
        local_18 = (int *)FUN_0082a298(local_10,uVar4,uVar3);
        FUN_008259b8(local_18,&local_2c);
        UVar7 = 0;
        iVar6 = 0;
        iVar5 = 0;
        pHVar2 = (HDC)FUN_00825ce8(local_18);
        ImageList_Draw(local_c,i,pHVar2,iVar5,iVar6,UVar7);
        local_1c = (int *)FUN_0082a298(local_14,extraout_EDX_01,extraout_ECX_03);
        FUN_008259b8(local_1c,&local_2c);
        UVar7 = 0x10;
        iVar6 = 0;
        iVar5 = 0;
        pHVar2 = (HDC)FUN_00825ce8(local_1c);
        ImageList_Draw(local_c,i,pHVar2,iVar5,iVar6,UVar7);
        FUN_00847010(local_8,local_10,local_14);
        uVar3 = extraout_ECX_04;
        uVar4 = extraout_EDX_02;
      }
      i = i + 1;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  *in_FS_OFFSET = uStack_5c;
  puStack_54 = &LAB_008475a2;
  puStack_58 = (undefined1 *)0x84759a;
  FUN_00803b84(local_14);
  return;
}

