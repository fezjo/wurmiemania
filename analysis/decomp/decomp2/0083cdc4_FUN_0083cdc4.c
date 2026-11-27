// 0083cdc4 FUN_0083cdc4 size=362

void FUN_0083cdc4(byte param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int *piVar4;
  int iVar5;
  int iVar6;
  undefined4 local_1c;
  int local_18;
  byte local_14;
  int local_c;
  int local_8;
  
  (**(code **)(**(int **)(param_4 + -0xc) + 8))();
  if (((*(int *)(param_4 + -0x10) != 0) &&
      (((param_1 == 0 || (*(char *)(*(int *)(param_4 + -0x10) + 0x57) != '\0')) ||
       (((*(byte *)(*(int *)(param_4 + -0x10) + 0x1c) & 0x10) != 0 &&
        ((*(byte *)(*(int *)(param_4 + -0x10) + 0x51) & 4) == 0)))))) &&
     (param_1 == *(byte *)(*(int *)(param_4 + -0x10) + 0x5b))) {
    FUN_00819188(*(int **)(param_4 + -0xc),*(int *)(param_4 + -0x10));
  }
  local_c = FUN_0083d5b8(*(int *)(param_4 + -4));
  if (-1 < local_c + -1) {
    local_8 = 0;
    do {
      iVar1 = FUN_0083d57c(*(int *)(param_4 + -4),local_8);
      if (((param_1 == *(byte *)(iVar1 + 0x5b)) &&
          ((((param_1 == 0 || (*(char *)(iVar1 + 0x57) != '\0')) ||
            (DAT_0083cf30 == (DAT_0083cf30 & *(uint *)(iVar1 + 0x50)))) ||
           (((*(byte *)(iVar1 + 0x1c) & 0x10) != 0 && ((*(byte *)(iVar1 + 0x51) & 4) == 0)))))) &&
         (iVar1 != *(int *)(param_4 + -0x10))) {
        for (iVar5 = 0; iVar5 < *(int *)(*(int *)(param_4 + -0xc) + 8); iVar5 = iVar5 + 1) {
          iVar6 = param_4;
          iVar2 = FUN_00819334(*(undefined4 **)(param_4 + -0xc),iVar5);
          uVar3 = FUN_0083c8f8(iVar1,iVar2,param_1,iVar6);
          if ((char)uVar3 != '\0') break;
        }
        FUN_008193b0(*(int **)(param_4 + -0xc),iVar5,iVar1);
      }
      local_8 = local_8 + 1;
      local_c = local_c + -1;
    } while (local_c != 0);
  }
  local_c = *(int *)(*(int *)(param_4 + -0xc) + 8);
  if (-1 < local_c + -1) {
    local_8 = 0;
    do {
      local_1c = *(undefined4 *)(param_4 + -0xc);
      local_18 = local_8;
      iVar1 = param_4;
      local_14 = param_1;
      piVar4 = (int *)FUN_00819334(*(undefined4 **)(param_4 + -0xc),local_8);
      FUN_0083c984(piVar4,param_1,&local_1c,iVar1);
      local_8 = local_8 + 1;
      local_c = local_c + -1;
    } while (local_c != 0);
  }
  return;
}

