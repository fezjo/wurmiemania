// 008ba554 FUN_008ba554 size=406

void FUN_008ba554(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int *piVar1;
  uint uVar2;
  uint uVar3;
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
  uint extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  uint extraout_EDX_02;
  undefined4 extraout_EDX_03;
  undefined4 extraout_EDX_04;
  uint local_8;
  
  local_8 = 0;
  do {
    uVar2 = FUN_00803d80(*(int **)(DAT_008c87b4 + 0x310),PTR_PTR_0088e490,param_3);
    uVar3 = local_8;
    if (0xb < local_8) {
      uVar2 = thunk_FUN_00802898(uVar2);
      uVar3 = extraout_EDX;
    }
    *(uint *)(&DAT_00908d88 + uVar3 * 4) = uVar2;
    uVar3 = local_8;
    if (0xb < local_8) {
      uVar3 = thunk_FUN_00802898(local_8);
    }
    piVar1 = *(int **)(&DAT_00908d88 + uVar3 * 4);
    FUN_008777fc(piVar1[0x24],*(undefined4 *)(DAT_008c87b4 + 0x330));
    FUN_00888ce4(piVar1,extraout_EDX_00,extraout_ECX,192.0);
    FUN_00888cbc(piVar1,extraout_EDX_01,extraout_ECX_00,96.0);
    FUN_0086cdb8((int *)piVar1[0x11],0,extraout_ECX_01,0x43a00000);
    FUN_0086cdb8((int *)piVar1[0x11],1,extraout_ECX_02,0x43700000);
    FUN_0087783c(piVar1[0x24],(uint *)&DAT_008ba6f4);
    (**(code **)(*piVar1 + 0x3c))(piVar1,0);
    uVar2 = FUN_00803d80(*(int **)(DAT_008c87b4 + 0x310),PTR_PTR_0088e490,extraout_ECX_03);
    uVar3 = local_8;
    if (0xb < local_8) {
      uVar2 = thunk_FUN_00802898(uVar2);
      uVar3 = extraout_EDX_02;
    }
    *(uint *)(&DAT_00908db8 + uVar3 * 4) = uVar2;
    uVar3 = local_8;
    if (0xb < local_8) {
      uVar3 = thunk_FUN_00802898(local_8);
    }
    piVar1 = *(int **)(&DAT_00908db8 + uVar3 * 4);
    FUN_008777fc(piVar1[0x24],*(undefined4 *)(DAT_008c87b4 + 0x330));
    FUN_00888ce4(piVar1,extraout_EDX_03,extraout_ECX_04,16.0);
    FUN_00888cbc(piVar1,extraout_EDX_04,extraout_ECX_05,16.0);
    FUN_0086cdb8((int *)piVar1[0x11],0,extraout_ECX_06,0x43a00000);
    FUN_0086cdb8((int *)piVar1[0x11],1,extraout_ECX_07,0x43700000);
    FUN_0087783c(piVar1[0x24],(uint *)"cherry");
    (**(code **)(*piVar1 + 0x3c))(piVar1,0);
    local_8 = local_8 + 1;
    param_3 = extraout_ECX_08;
  } while (local_8 != 0xc);
  return;
}

