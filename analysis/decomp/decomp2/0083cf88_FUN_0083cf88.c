// 0083cf88 FUN_0083cf88 size=252

void FUN_0083cf88(int *param_1,undefined4 param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int *piVar3;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined4 extraout_EDX_03;
  undefined4 extraout_EDX_04;
  undefined4 extraout_EDX_05;
  undefined4 extraout_EDX_06;
  undefined4 extraout_EDX_07;
  undefined4 *in_FS_OFFSET;
  undefined1 *puVar4;
  undefined1 *puVar5;
  undefined1 *puVar6;
  undefined1 *puVar7;
  undefined1 *puVar8;
  undefined1 *puVar9;
  undefined1 *puVar10;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  
  puVar4 = (undefined1 *)((int)register0x00000010 + -4);
  puVar5 = (undefined1 *)((int)register0x00000010 + -4);
  puVar6 = (undefined1 *)((int)register0x00000010 + -4);
  puVar7 = (undefined1 *)((int)register0x00000010 + -4);
  puVar8 = (undefined1 *)((int)register0x00000010 + -4);
  puVar9 = (undefined1 *)((int)register0x00000010 + -4);
  puVar10 = (undefined1 *)((int)register0x00000010 + -4);
  if ((((char)param_1[0x6a] != '\0') && (*(char *)((int)param_1 + 0x1a7) != '\0')) &&
     (param_1[0x5f] != 0)) {
    puStack_1c = (undefined1 *)0x83cfcc;
    (**(code **)(*(int *)param_1[0x5f] + 0x2c))((int *)param_1[0x5f],0);
  }
  puStack_20 = (undefined1 *)0x83cfd2;
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  uVar2 = FUN_0083cf34();
  puVar1 = puStack_1c;
  if ((char)uVar2 != '\0') {
    puStack_1c = (undefined1 *)0x83cfe9;
    (**(code **)(*param_1 + 0x8c))(param_1,param_3);
    puStack_1c = (undefined1 *)0x83cff5;
    piVar3 = (int *)FUN_00803b54((int *)PTR_PTR_008169f4,'\x01',extraout_ECX);
    puStack_20 = &LAB_0083d067;
    uStack_24 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_24;
    puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0083cdc4(1,extraout_EDX_00,extraout_ECX_00,(int)register0x00000010 + -4);
    FUN_0083cdc4(2,extraout_EDX_01,puVar4,(int)register0x00000010 + -4);
    FUN_0083cdc4(3,extraout_EDX_02,puVar5,(int)register0x00000010 + -4);
    FUN_0083cdc4(4,extraout_EDX_03,puVar6,(int)register0x00000010 + -4);
    FUN_0083cdc4(5,extraout_EDX_04,puVar7,(int)register0x00000010 + -4);
    FUN_0083cdc4(6,extraout_EDX_05,puVar8,(int)register0x00000010 + -4);
    FUN_0083cdc4(0,extraout_EDX_06,puVar9,(int)register0x00000010 + -4);
    FUN_00803d80(param_1,extraout_EDX_07,puVar10);
    *in_FS_OFFSET = uStack_24;
    puStack_1c = (undefined1 *)0x83d06e;
    puStack_20 = (undefined1 *)0x83d066;
    FUN_00803b84(piVar3);
    return;
  }
  if (*(char *)((int)param_1 + 0x1a6) != '\0') {
    puStack_1c = (undefined1 *)0x83d086;
    FUN_00803d80(param_1,extraout_EDX,puVar1);
  }
  return;
}

