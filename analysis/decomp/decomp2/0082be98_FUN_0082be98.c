// 0082be98 FUN_0082be98 size=233

int * FUN_0082be98(undefined4 param_1,undefined4 param_2,uint param_3)

{
  int *piVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  uint uVar4;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_EDX;
  uint uVar5;
  uint extraout_EDX_00;
  uint uVar6;
  uint uVar7;
  undefined4 *in_FS_OFFSET;
  RECT *pRVar8;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  RECT local_1c;
  int *local_c;
  undefined4 local_8;
  
  puStack_2c = (undefined1 *)0x82beb2;
  local_8 = param_3;
  local_c = FUN_00829cd0((int *)PTR_PTR_00823e9c,'\x01',param_3);
  puStack_30 = &LAB_0082bf77;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(*local_c + 0x40))(local_c,8);
  (**(code **)(*local_c + 0x34))(local_c,8);
  piVar1 = (int *)FUN_0082a298(local_c,extraout_EDX,extraout_ECX);
  FUN_00825730((int *)piVar1[5],'\0');
  FUN_00825614((int *)piVar1[5],param_2);
  uVar2 = (**(code **)(*local_c + 0x20))();
  pRVar8 = &local_1c;
  uVar3 = (**(code **)(*local_c + 0x2c))();
  FUN_00817c74(0,0,uVar3,&pRVar8->left,uVar2);
  FUN_008259b8(piVar1,&local_1c);
  uVar7 = 0;
  uVar2 = extraout_ECX_00;
  do {
    uVar6 = 0;
    do {
      uVar4 = uVar7 & 0x80000001;
      if ((int)uVar4 < 0) {
        uVar4 = (uVar4 - 1 | 0xfffffffe) + 1;
      }
      uVar5 = uVar6 & 0x80000001;
      if ((int)uVar5 < 0) {
        uVar5 = (uVar5 - 1 | 0xfffffffe) + 1;
      }
      if (uVar4 == uVar5) {
        FUN_00825ca0(piVar1,uVar6,uVar7,local_8);
        uVar2 = extraout_ECX_01;
        uVar5 = extraout_EDX_00;
      }
      uVar6 = uVar6 + 1;
    } while (uVar6 != 9);
    uVar7 = uVar7 + 1;
  } while (uVar7 != 9);
  FUN_00829f54(local_c,uVar5,uVar2);
  *in_FS_OFFSET = uStack_34;
  return local_c;
}

