// 00847900 FUN_00847900 size=201

undefined1 FUN_00847900(int *param_1,int *param_2)

{
  undefined1 uVar1;
  int iVar2;
  int iVar3;
  undefined4 *puVar4;
  int *piVar5;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 uVar6;
  undefined4 extraout_ECX_01;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  
  if (param_2 != (int *)0x0) {
    puStack_20 = (undefined1 *)0x847918;
    iVar2 = FUN_008470dc(param_1);
    puStack_20 = (undefined1 *)0x847921;
    iVar3 = FUN_008470dc(param_2);
    if (iVar2 == iVar3) {
      puStack_20 = (undefined1 *)0x847935;
      iVar2 = FUN_008470dc(param_1);
      uVar6 = extraout_ECX;
      if (iVar2 == 0) {
        puStack_20 = (undefined1 *)0x847940;
        iVar2 = FUN_008470dc(param_2);
        uVar6 = extraout_ECX_00;
        if (iVar2 == 0) {
          return 1;
        }
      }
      puStack_20 = (undefined1 *)0x847959;
      puVar4 = (undefined4 *)FUN_00803b54((int *)PTR_PTR_00817348,'\x01',uVar6);
      puStack_24 = &LAB_008479dc;
      uStack_28 = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_28;
      puStack_2c = (undefined1 *)0x847974;
      puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
      (**(code **)(*param_1 + 0x3c))(param_1,puVar4);
      puStack_2c = (undefined1 *)0x847980;
      piVar5 = (int *)FUN_00803b54((int *)PTR_PTR_00817348,'\x01',extraout_ECX_01);
      puStack_30 = &LAB_008479bf;
      uStack_34 = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_34;
      puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
      (**(code **)(*param_2 + 0x3c))(param_2,piVar5);
      FUN_008478bc(puVar4,piVar5);
      *in_FS_OFFSET = uStack_34;
      puStack_2c = &LAB_008479c6;
      puStack_30 = (undefined1 *)0x8479be;
      uVar1 = FUN_00803b84(piVar5);
      return uVar1;
    }
  }
  return 0;
}

