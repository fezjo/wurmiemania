// 0081c97c FUN_0081c97c size=289

void FUN_0081c97c(void)

{
  int *piVar1;
  int *piVar2;
  int *piVar3;
  int iVar4;
  uint uVar5;
  undefined4 uVar6;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 uVar7;
  int iVar8;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_4c;
  undefined1 *puStack_48;
  undefined1 *puStack_44;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  
  puStack_20 = (undefined1 *)0x81c98f;
  (**(code **)(*DAT_008c5848 + 0x14))();
  puStack_24 = &LAB_0081cb15;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  puStack_2c = (undefined1 *)0x81c9a7;
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  piVar1 = (int *)FUN_00819724(DAT_008c5864);
  puStack_30 = &LAB_0081caf6;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  if (piVar1[2] < 1) {
    *in_FS_OFFSET = uStack_34;
    puStack_2c = &LAB_0081cafd;
    puStack_30 = (undefined1 *)0x81caf5;
    FUN_00819788(DAT_008c5864);
    return;
  }
  puStack_38 = (undefined1 *)0x81c9cd;
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00803b54((int *)PTR_PTR_008169f4,'\x01',extraout_ECX);
  puStack_3c = &LAB_0081cad7;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  puStack_44 = (undefined1 *)0x81c9ea;
  puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
  piVar2 = (int *)FUN_00803b54((int *)PTR_PTR_008169f4,'\x01',extraout_ECX_00);
  puStack_48 = &LAB_0081ca85;
  uStack_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_4c;
  iVar8 = 0;
  puStack_44 = (undefined1 *)((int)register0x00000010 + -4);
  do {
    while( true ) {
      if (piVar1[2] <= iVar8) {
        *in_FS_OFFSET = uStack_4c;
        puStack_44 = &LAB_0081ca8c;
        puStack_48 = (undefined1 *)0x81ca84;
        FUN_00803b84(piVar2);
        return;
      }
      piVar3 = (int *)FUN_00819334(piVar1,iVar8);
      iVar4 = FUN_00818ca4(piVar3[4]);
      uVar6 = extraout_ECX_01;
      uVar7 = extraout_EDX;
      if (iVar4 == 0) break;
LAB_0081ca2a:
      if (iVar4 != 0) {
        uVar6 = FUN_0081c834(iVar4,(char *)piVar3[5]);
        (**(code **)*piVar3)(piVar3,uVar6);
        uVar6 = extraout_ECX_03;
        uVar7 = extraout_EDX_01;
      }
      FUN_0081c8fc(piVar3[1],uVar7,uVar6,(int)register0x00000010 + -4);
      FUN_008191d4(piVar1,iVar8);
      FUN_00803b84(piVar3);
    }
    uVar5 = FUN_0081574c((int *)piVar3[1],(undefined4 *)piVar3[3]);
    uVar6 = extraout_ECX_02;
    uVar7 = extraout_EDX_00;
    if (uVar5 != 0) goto LAB_0081ca2a;
    FUN_0081c934(piVar3[1],extraout_EDX_00,extraout_ECX_02,(int)register0x00000010 + -4);
    iVar8 = iVar8 + 1;
  } while( true );
}

