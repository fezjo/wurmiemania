// 008b423c FUN_008b423c size=144

void FUN_008b423c(void)

{
  int iVar1;
  uint uVar2;
  undefined4 extraout_ECX;
  double in_stack_00000004;
  int local_c;
  int local_8;
  
  iVar1 = FUN_0081a0a0(*(int *)(*(int *)(DAT_008c87b4 + 0x314) + 0x34));
  if (0 < iVar1) {
    iVar1 = FUN_0081a0a0(*(int *)(*(int *)(DAT_008c87b4 + 0x314) + 0x34));
    uVar2 = iVar1 - 1;
    if (SBORROW4(iVar1,1)) {
      uVar2 = thunk_FUN_00802898(uVar2);
    }
    if (-1 < (int)uVar2) {
      local_c = uVar2 + 1;
      local_8 = 0;
      do {
        iVar1 = FUN_00878b38(*(int *)(*(int *)(DAT_008c87b4 + 0x314) + 0x34),local_8);
        FUN_0087418c(*(int **)(*(int *)(*(int *)(iVar1 + 0x18) + 0x18) + 0x1c),3,extraout_ECX,
                     (float)in_stack_00000004);
        local_8 = local_8 + 1;
        local_c = local_c + -1;
      } while (local_c != 0);
    }
  }
  return;
}

