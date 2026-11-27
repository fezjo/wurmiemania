// 008607b8 FUN_008607b8 size=56

void FUN_008607b8(undefined4 *param_1,undefined4 *param_2,undefined4 *param_3)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  
  puVar2 = &DAT_008c337c;
  puVar3 = param_3;
  for (iVar1 = 0x10; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar3 = *puVar2;
    puVar2 = puVar2 + 1;
    puVar3 = puVar3 + 1;
  }
  *param_3 = *param_1;
  param_3[0xc] = *param_2;
  param_3[5] = param_1[1];
  param_3[0xd] = param_2[1];
  param_3[10] = param_1[2];
  param_3[0xe] = param_2[2];
  return;
}

