// 0083f00c FUN_0083f00c size=223

void FUN_0083f00c(int *param_1,undefined4 param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  int iVar2;
  int *piVar3;
  HKL hkl;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (undefined *)0x0;
  puStack_1c = &LAB_0083f0eb;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  if (PTR_DAT_008c4104[0xc] != '\0') {
    puVar1 = (undefined1 *)((int)register0x00000010 + -4);
    if (param_1[0x62] != 0) {
      FUN_0085766c(*(int *)PTR_DAT_008c40cc,&local_8,param_3);
      iVar2 = FUN_00808a98((undefined *)param_1[0x62],local_8);
      puVar1 = puStack_18;
      if (iVar2 != 0) {
        piVar3 = (int *)FUN_0085746c(*(int *)PTR_DAT_008c40cc,extraout_EDX,extraout_ECX);
        iVar2 = (**(code **)(*piVar3 + 0x14))();
        puVar1 = puStack_18;
        if (iVar2 != 0) {
          hkl = *(HKL *)(*(int *)PTR_DAT_008c40cc + 0x3c);
          if ((char)param_1[0x61] != '\0') {
            piVar3 = (int *)FUN_0085746c(*(int *)PTR_DAT_008c40cc,extraout_EDX_00,extraout_ECX_00);
            iVar2 = (**(code **)(*piVar3 + 0x54))(piVar3,param_1[0x62]);
            if (-1 < iVar2) {
              piVar3 = (int *)FUN_0085746c(*(int *)PTR_DAT_008c40cc,extraout_EDX_01,extraout_ECX_01)
              ;
              hkl = (HKL)(**(code **)(*piVar3 + 0x18))(piVar3,iVar2);
            }
          }
          ActivateKeyboardLayout(hkl,1);
          puVar1 = puStack_18;
        }
      }
    }
    puStack_18 = puVar1;
    iVar2 = FUN_00840888(param_1);
    FUN_008453c4(iVar2,(char)param_1[0x61]);
  }
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_0083f0f2;
  puStack_1c = (undefined1 *)0x83f0ea;
  FUN_00804934(&local_8);
  return;
}

