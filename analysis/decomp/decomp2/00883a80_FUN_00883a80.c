// 00883a80 FUN_00883a80 size=672

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00883a80(int param_1,undefined4 param_2,uint param_3)

{
  int iVar1;
  int *piVar2;
  uint extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 uVar3;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined4 uVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  undefined4 uStack_54;
  undefined1 *puStack_50;
  undefined1 *puStack_4c;
  undefined4 uStack_48;
  undefined1 *puStack_44;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  double local_24;
  undefined8 local_1c;
  undefined8 local_14;
  undefined4 local_8;
  
  if (*(int *)(param_1 + 0x98) < 0) {
    return;
  }
  local_8 = param_1;
  if (*(char *)(param_1 + 0x58) != '\0') {
    if (-1 < (int)*(DWORD *)(param_1 + 0x5c)) {
      puStack_44 = (undefined1 *)0x883ab4;
      Sleep(*(DWORD *)(param_1 + 0x5c));
      param_3 = extraout_ECX;
      param_2 = extraout_EDX;
    }
    if ((*(char *)(local_8 + 0x60) == '\x01') &&
       ((FUN_00859588(*(int *)PTR_DAT_008c3eb8,param_2,param_3), DAT_008c8740 == 0 ||
        (iVar1 = FUN_00819390(DAT_008c8740,local_8), iVar1 < 0)))) {
      return;
    }
  }
  *(int *)(local_8 + 0x98) = *(int *)(local_8 + 0x98) + 1;
  puStack_44 = &LAB_00883d21;
  uStack_48 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_48;
  if ((*(char *)(local_8 + 0x58) != '\0') && (*(char *)(local_8 + 0x58) != '\0')) {
    puStack_4c = (undefined1 *)0x883b20;
    FUN_00883dfc(local_8);
    local_1c = (double)in_ST0;
    local_14 = local_1c - *(double *)(local_8 + 0x40);
    if ((*(double *)(local_8 + 0x80) <= local_14) && (*(double *)(local_8 + 0x88) <= local_14)) {
      uVar4 = extraout_EDX_00;
      if (((double)_DAT_00883d30 < *(double *)(local_8 + 0x78)) &&
         (*(double *)(local_8 + 0x78) < local_14)) {
        *(double *)(local_8 + 0x70) =
             (local_14 - *(double *)(local_8 + 0x78)) / *(double *)(local_8 + 0x38) +
             *(double *)(local_8 + 0x70);
        uVar4 = *(undefined4 *)(local_8 + 0x7c);
        local_14 = *(double *)(local_8 + 0x78);
        local_1c = *(double *)(local_8 + 0x40) + local_14;
      }
      local_24 = local_14;
      uVar3 = extraout_ECX_00;
      if ((double)_DAT_00883d30 < *(double *)(local_8 + 0x88)) {
        uVar4 = *(undefined4 *)(local_8 + 0x8c);
        local_14 = *(double *)(local_8 + 0x88);
      }
      for (; local_14 <= local_24; local_24 = local_24 - local_14) {
        *(double *)(local_8 + 0x40) = *(double *)(local_8 + 0x40) + local_14;
        if ((*(int *)(local_8 + 0x34) != 0) && (local_14 != (double)_DAT_00883d30)) {
          *(int *)(local_8 + 0x98) = -*(int *)(local_8 + 0x98);
          puStack_50 = &LAB_00883c5f;
          uStack_54 = *in_FS_OFFSET;
          *in_FS_OFFSET = &uStack_54;
          puStack_4c = (undefined1 *)((int)register0x00000010 + -4);
          FUN_008812ec(*(int *)(local_8 + 0x34),uVar4,uVar3,*(undefined4 *)(local_8 + 0x40),
                       *(undefined4 *)(local_8 + 0x44),(undefined4)local_14,local_14._4_4_);
          *in_FS_OFFSET = uStack_54;
          *(int *)(local_8 + 0x98) = -*(int *)(local_8 + 0x98);
          return;
        }
        local_34 = (undefined4)local_14;
        local_30 = local_14._4_4_;
        local_2c = *(undefined4 *)(local_8 + 0x40);
        uVar4 = *(undefined4 *)(local_8 + 0x44);
        local_28 = uVar4;
        if ((*(int *)(local_8 + 0x30) != 0) &&
           (iVar1 = *(int *)(*(int *)(local_8 + 0x30) + 8), -1 < iVar1 + -1)) {
          iVar5 = 0;
          do {
            puStack_4c = (undefined1 *)0x883ca3;
            piVar2 = (int *)FUN_00819334(*(undefined4 **)(local_8 + 0x30),iVar5);
            puStack_4c = (undefined1 *)0x883cab;
            (**(code **)(*piVar2 + 0x30))(piVar2,&local_34);
            iVar5 = iVar5 + 1;
            iVar1 = iVar1 + -1;
            uVar3 = extraout_ECX_01;
            uVar4 = extraout_EDX_01;
          } while (iVar1 != 0);
        }
        if ((*(short *)(local_8 + 0x92) != 0) && ((*(byte *)(local_8 + 0x1c) & 0x10) == 0)) {
          puStack_4c = (undefined1 *)local_14._4_4_;
          puStack_50 = (undefined1 *)(undefined4)local_14;
          uStack_54 = local_1c._4_4_;
          (**(code **)(local_8 + 0x90))(*(undefined4 *)(local_8 + 0x94),local_8);
          uVar3 = extraout_ECX_02;
          uVar4 = extraout_EDX_02;
        }
        if (local_14 <= (double)_DAT_00883d30) break;
      }
    }
  }
  *in_FS_OFFSET = uStack_48;
  *(int *)(local_8 + 0x98) = *(int *)(local_8 + 0x98) + -1;
  return;
}

