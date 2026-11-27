// 00857b40 FUN_00857b40 size=331

void FUN_00857b40(char param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int *piVar5;
  undefined4 extraout_ECX;
  int iVar6;
  int local_c;
  
  (**(code **)(**(int **)(param_4 + -8) + 8))();
  if ((((*(int *)(param_4 + -0xc) != 0) && (*(int *)(*(int *)(param_4 + -0xc) + 0x30) == 0)) &&
      ((*(byte *)(*(int *)(param_4 + -0xc) + 0x1c) & 0x10) == 0)) &&
     (((*(char *)(*(int *)(param_4 + -0xc) + 0x57) != '\0' &&
       (*(char *)(*(int *)(param_4 + -0xc) + 0x5b) == param_1)) &&
      (*(char *)(*(int *)(param_4 + -0xc) + 0x22b) != '\x01')))) {
    FUN_00819188(*(int **)(param_4 + -8),*(int *)(param_4 + -0xc));
  }
  iVar1 = FUN_00857298(*(int *)(param_4 + -0x10));
  if (-1 < iVar1 + -1) {
    local_c = 0;
    do {
      iVar2 = FUN_00857284(*(int *)(param_4 + -0x10),local_c);
      if (((*(int *)(iVar2 + 0x30) == 0) && (*(char *)(iVar2 + 0x5b) == param_1)) &&
         (((*(byte *)(iVar2 + 0x1c) & 0x10) == 0 &&
          (((*(char *)(iVar2 + 0x57) != '\0' && (*(char *)(iVar2 + 0x22b) != '\x01')) &&
           (iVar2 != *(int *)(param_4 + -0xc))))))) {
        for (iVar6 = 0; iVar6 < *(int *)(*(int *)(param_4 + -8) + 8); iVar6 = iVar6 + 1) {
          iVar3 = FUN_00819334(*(undefined4 **)(param_4 + -8),iVar6);
          uVar4 = FUN_00857930(iVar2,iVar3,param_1);
          if ((char)uVar4 != '\0') break;
        }
        FUN_008193b0(*(int **)(param_4 + -8),iVar6,iVar2);
      }
      local_c = local_c + 1;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  iVar1 = *(int *)(*(int *)(param_4 + -8) + 8);
  if (-1 < iVar1 + -1) {
    local_c = 0;
    do {
      iVar2 = param_4;
      piVar5 = (int *)FUN_00819334(*(undefined4 **)(param_4 + -8),local_c);
      FUN_00857990(piVar5,param_1,extraout_ECX,iVar2);
      local_c = local_c + 1;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  return;
}

