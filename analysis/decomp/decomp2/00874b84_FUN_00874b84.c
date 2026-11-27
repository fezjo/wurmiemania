// 00874b84 FUN_00874b84 size=171

int FUN_00874b84(int param_1,undefined4 param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  int *piVar2;
  int iVar3;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_EDX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_14;
  undefined1 *puStack_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = param_1;
  if (*(int *)(param_1 + 0x28) == 0) {
    puStack_c = (undefined1 *)0x874ba4;
    piVar2 = FUN_008712c0((int *)PTR_PTR_00870f58,'\x01',param_3);
    *(int **)(local_8 + 0x28) = piVar2;
    puStack_c = (undefined1 *)0x874bb2;
    iVar3 = FUN_00874c5c(local_8,local_8,extraout_ECX);
    if (*(short *)(iVar3 + 0x12) != 0) {
      puStack_c = (undefined1 *)0x874bc1;
      iVar3 = FUN_00874c5c(local_8,extraout_EDX,extraout_ECX_00);
      *(undefined4 *)(iVar3 + 0x10) = 0;
      *(undefined4 *)(iVar3 + 0x14) = 0;
      puStack_10 = &LAB_00874c10;
      uStack_14 = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_14;
      puStack_c = (undefined1 *)((int)register0x00000010 + -4);
      iVar3 = FUN_00874c5c(local_8,0,extraout_ECX_01);
      (**(code **)(**(int **)(local_8 + 0x28) + 8))
                (*(int **)(local_8 + 0x28),*(undefined4 *)(iVar3 + 0xc));
      puVar1 = puStack_c;
      *in_FS_OFFSET = uStack_14;
      puStack_c = (undefined1 *)0x874c2d;
      puStack_10 = (undefined1 *)0x874c02;
      iVar3 = FUN_00874c5c(local_8,uStack_14,puVar1);
      *(int *)(iVar3 + 0x14) = local_8;
      *(undefined1 **)(iVar3 + 0x10) = &LAB_00874c50;
      return iVar3;
    }
    puStack_c = (undefined1 *)0x874c1f;
    iVar3 = FUN_00874c5c(local_8,extraout_EDX,extraout_ECX_00);
    puStack_c = (undefined1 *)0x874c2d;
    (**(code **)(**(int **)(local_8 + 0x28) + 8))
              (*(int **)(local_8 + 0x28),*(undefined4 *)(iVar3 + 0xc));
  }
  return *(int *)(local_8 + 0x28);
}

