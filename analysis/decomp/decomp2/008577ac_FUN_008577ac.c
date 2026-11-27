// 008577ac FUN_008577ac size=325

void FUN_008577ac(int param_1)

{
  undefined1 *puVar1;
  BOOL BVar2;
  HFONT pHVar3;
  HGDIOBJ pvVar4;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 uVar5;
  undefined4 extraout_ECX_01;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1a8;
  undefined1 *puStack_1a4;
  undefined1 *puStack_1a0;
  undefined4 local_195 [40];
  LOGFONTA local_f5;
  LOGFONTA local_b9 [2];
  LOGFONTA local_41;
  char local_5;
  
  puStack_1a0 = (undefined1 *)((int)&(&local_41)[1].lfHeight + 1);
  local_5 = '\0';
  if (DAT_008c5bdc != 0) {
    local_5 = *(char *)(DAT_008c5bdc + 0x88);
  }
  puStack_1a4 = &LAB_008578f1;
  uStack_1a8 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1a8;
  puVar1 = (undefined1 *)((int)&(&local_41)[1].lfHeight + 1);
  if (DAT_008c5bdc != 0) {
    FUN_00859d44(DAT_008c5bdc,'\0');
    puVar1 = puStack_1a0;
  }
  puStack_1a0 = puVar1;
  BVar2 = SystemParametersInfoA(0x1f,0x3c,&local_41,0);
  if (BVar2 == 0) {
    pvVar4 = GetStockObject(0xd);
    FUN_00825004(*(int **)(param_1 + 0x84),pvVar4);
  }
  else {
    pHVar3 = CreateFontIndirectA(&local_41);
    FUN_00825004(*(int **)(param_1 + 0x84),pHVar3);
  }
  local_195[0] = 0x154;
  BVar2 = SystemParametersInfoA(0x29,0,local_195,0);
  if (BVar2 == 0) {
    FUN_008250e8(*(int **)(param_1 + 0x80),8);
    pvVar4 = GetStockObject(0xd);
    FUN_00825004(*(int **)(param_1 + 0x88),pvVar4);
    uVar5 = extraout_ECX_00;
  }
  else {
    pHVar3 = CreateFontIndirectA(local_b9);
    FUN_00825004(*(int **)(param_1 + 0x80),pHVar3);
    pHVar3 = CreateFontIndirectA(&local_f5);
    FUN_00825004(*(int **)(param_1 + 0x88),pHVar3);
    uVar5 = extraout_ECX;
  }
  FUN_00824e48(*(int **)(param_1 + 0x80),-0xffffe9,uVar5);
  FUN_00824e48(*(int **)(param_1 + 0x88),-0xfffff9,extraout_ECX_01);
  *in_FS_OFFSET = uStack_1a8;
  puStack_1a0 = &LAB_008578f8;
  if (DAT_008c5bdc != 0) {
    puStack_1a4 = (undefined1 *)0x8578f0;
    FUN_00859d44(DAT_008c5bdc,local_5);
  }
  return;
}

