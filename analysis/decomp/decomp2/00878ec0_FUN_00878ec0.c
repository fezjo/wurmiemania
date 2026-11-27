// 00878ec0 FUN_00878ec0 size=1086

void FUN_00878ec0(int param_1,int *param_2)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int *piVar6;
  int *piVar7;
  int iVar8;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  undefined4 extraout_ECX_04;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_50;
  undefined1 *puStack_4c;
  undefined1 *puStack_48;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  int local_2c;
  int local_28;
  int local_14;
  int local_10;
  undefined1 local_c [8];
  
  puStack_3c = (undefined1 *)0x878edc;
  (**(code **)(*param_2 + 8))(param_2,2);
  puStack_3c = (undefined1 *)0x878ee7;
  uVar2 = FUN_0081a0a0(*(int *)(param_1 + 0x34));
  puStack_3c = (undefined1 *)0x878ef1;
  (**(code **)(*param_2 + 8))(param_2,uVar2);
  puStack_3c = (undefined1 *)0x878efc;
  local_28 = FUN_0081a0a0(*(int *)(param_1 + 0x34));
  if (-1 < local_28 + -1) {
    local_10 = 0;
    do {
      puStack_3c = (undefined1 *)0x878f1e;
      iVar3 = FUN_00878b38(*(int *)(param_1 + 0x34),local_10);
      puStack_3c = (undefined1 *)0x878f2f;
      (**(code **)(*param_2 + 0x10))(param_2,*(undefined4 *)(iVar3 + 0x10));
      puStack_3c = (undefined1 *)0x878f3a;
      iVar4 = FUN_008777a4(*(int *)(iVar3 + 0x18));
      piVar1 = *(int **)(iVar4 + 0x24);
      puStack_3c = (undefined1 *)0x878f48;
      uVar5 = FUN_00876050(iVar4);
      if ((char)uVar5 != '\0') {
        puStack_3c = (undefined1 *)0x878f5d;
        uVar2 = FUN_00803d10(piVar1,(int)PTR_PTR_008726e8);
        if ((char)uVar2 != '\0') {
          puStack_3c = (undefined1 *)0x878f6c;
          iVar4 = FUN_00874c5c((int)piVar1,extraout_EDX,extraout_ECX);
          if (*(int *)(iVar4 + 0xc) != 0) {
            puStack_3c = (undefined1 *)0x878f80;
            (**(code **)(*param_2 + 0xc))(param_2,1);
            puStack_3c = (undefined1 *)0x878f8e;
            piVar6 = FUN_0081c300((int *)PTR_PTR_008173c4,'\x01',(undefined4 *)0x0);
            puStack_40 = &LAB_0087901a;
            uStack_44 = *in_FS_OFFSET;
            *in_FS_OFFSET = &uStack_44;
            puStack_48 = (undefined1 *)0x878fab;
            puStack_3c = local_c + 8;
            piVar7 = FUN_00829cd0((int *)PTR_PTR_00823e9c,'\x01',extraout_ECX_00);
            puStack_4c = &LAB_00878fef;
            uStack_50 = *in_FS_OFFSET;
            *in_FS_OFFSET = &uStack_50;
            puStack_48 = local_c + 8;
            iVar3 = FUN_00874c5c((int)piVar1,extraout_EDX_00,extraout_ECX_01);
            (**(code **)(*piVar7 + 8))(piVar7,*(undefined4 *)(iVar3 + 0xc));
            (**(code **)(*piVar7 + 0x58))(piVar7,piVar6);
            *in_FS_OFFSET = uStack_50;
            puStack_48 = &LAB_00878ff6;
            puStack_4c = (undefined1 *)0x878fee;
            FUN_00803b84(piVar7);
            return;
          }
        }
      }
      puStack_3c = (undefined1 *)0x87902b;
      (**(code **)(*param_2 + 0xc))(param_2,0);
      iVar4 = *(int *)(*(int *)(iVar3 + 0x18) + 0x18);
      puStack_3c = (undefined1 *)0x87903c;
      iVar8 = FUN_008742ac(*(int *)(iVar4 + 0x18));
      puStack_3c = (undefined1 *)0x87904b;
      (**(code **)(*param_2 + 4))(param_2,iVar8,0xc);
      puStack_3c = (undefined1 *)0x879053;
      iVar8 = FUN_008742ac(*(int *)(iVar4 + 0x1c));
      puStack_3c = (undefined1 *)0x879062;
      (**(code **)(*param_2 + 4))(param_2,iVar8,0x10);
      puStack_3c = (undefined1 *)0x87906a;
      iVar8 = FUN_008742ac(*(int *)(iVar4 + 0x24));
      puStack_3c = (undefined1 *)0x879079;
      (**(code **)(*param_2 + 4))(param_2,iVar8,0xc);
      puStack_3c = (undefined1 *)0x879081;
      iVar4 = FUN_008742ac(*(int *)(iVar4 + 0x20));
      puStack_3c = (undefined1 *)0x879090;
      (**(code **)(*param_2 + 4))(param_2,iVar4,0xc);
      iVar4 = *(int *)(*(int *)(iVar3 + 0x18) + 0x18);
      puStack_3c = (undefined1 *)0x8790a9;
      (**(code **)(*param_2 + 4))(param_2,iVar4 + 0x29,1);
      puStack_3c = (undefined1 *)0x8790b6;
      (**(code **)(*param_2 + 8))(param_2,*(undefined1 *)(iVar4 + 0x28));
      puStack_3c = (undefined1 *)0x8790c1;
      iVar4 = FUN_00877738(*(int *)(iVar3 + 0x18));
      puStack_3c = (undefined1 *)0x8790cb;
      iVar8 = FUN_008742ac(*(int *)(iVar4 + 0x18));
      puStack_3c = (undefined1 *)0x8790da;
      (**(code **)(*param_2 + 4))(param_2,iVar8,0xc);
      puStack_3c = (undefined1 *)0x8790e2;
      iVar8 = FUN_008742ac(*(int *)(iVar4 + 0x1c));
      puStack_3c = (undefined1 *)0x8790f1;
      (**(code **)(*param_2 + 4))(param_2,iVar8,0x10);
      puStack_3c = (undefined1 *)0x8790f9;
      iVar8 = FUN_008742ac(*(int *)(iVar4 + 0x24));
      puStack_3c = (undefined1 *)0x879108;
      (**(code **)(*param_2 + 4))(param_2,iVar8,0xc);
      puStack_3c = (undefined1 *)0x879110;
      iVar8 = FUN_008742ac(*(int *)(iVar4 + 0x20));
      puStack_3c = (undefined1 *)0x87911f;
      (**(code **)(*param_2 + 4))(param_2,iVar8,0xc);
      puStack_3c = (undefined1 *)0x87912f;
      (**(code **)(*param_2 + 4))(param_2,iVar4 + 0x29,1);
      puStack_3c = (undefined1 *)0x87913c;
      (**(code **)(*param_2 + 8))(param_2,*(undefined1 *)(iVar4 + 0x28));
      puStack_3c = (undefined1 *)0x87914f;
      (**(code **)(*param_2 + 8))(param_2,*(undefined1 *)(*(int *)(iVar3 + 0x18) + 0x20));
      puStack_3c = (undefined1 *)0x87915c;
      (**(code **)(*param_2 + 8))(param_2,1);
      puStack_3c = (undefined1 *)0x879172;
      (**(code **)(*param_2 + 4))(param_2,*(int *)(iVar3 + 0x18) + 0x34,1);
      puStack_3c = (undefined1 *)0x87917d;
      iVar4 = FUN_0086cd78(*(int *)(iVar3 + 0x1c));
      puStack_3c = (undefined1 *)0x87918c;
      (**(code **)(*param_2 + 4))(param_2,iVar4,0xc);
      puStack_3c = (undefined1 *)0x879197;
      iVar4 = FUN_0086cd78(*(int *)(iVar3 + 0x20));
      puStack_3c = (undefined1 *)0x8791a6;
      (**(code **)(*param_2 + 4))(param_2,iVar4,0xc);
      puStack_3c = (undefined1 *)0x8791b4;
      (**(code **)(*param_2 + 0x10))(param_2,*(undefined4 *)(iVar3 + 0x68));
      puStack_3c = (undefined1 *)0x8791bf;
      iVar4 = FUN_0087791c(*(int *)(iVar3 + 0x18));
      puStack_3c = (undefined1 *)0x8791c4;
      uVar2 = FUN_0081a0a0(iVar4);
      puStack_3c = (undefined1 *)0x8791ce;
      (**(code **)(*param_2 + 8))(param_2,uVar2);
      puStack_3c = (undefined1 *)0x8791d9;
      iVar4 = FUN_0087791c(*(int *)(iVar3 + 0x18));
      puStack_3c = (undefined1 *)0x8791de;
      local_2c = FUN_0081a0a0(iVar4);
      if (-1 < local_2c + -1) {
        local_14 = 0;
        do {
          puStack_3c = (undefined1 *)0x8791fd;
          iVar4 = FUN_0087791c(*(int *)(iVar3 + 0x18));
          puStack_3c = (undefined1 *)0x879205;
          iVar4 = FUN_00877600(iVar4,local_14);
          piVar1 = *(int **)(*(int *)(iVar4 + 0xc) + 0x24);
          puStack_3c = (undefined1 *)0x87921e;
          uVar5 = FUN_00876050(*(int *)(iVar4 + 0xc));
          if ((char)uVar5 != '\0') {
            puStack_3c = (undefined1 *)0x879233;
            uVar2 = FUN_00803d10(piVar1,(int)PTR_PTR_008726e8);
            if ((char)uVar2 != '\0') {
              puStack_3c = (undefined1 *)0x879242;
              iVar8 = FUN_00874c5c((int)piVar1,extraout_EDX_01,extraout_ECX_02);
              if (*(int *)(iVar8 + 0xc) != 0) {
                puStack_3c = (undefined1 *)0x879256;
                (**(code **)(*param_2 + 0xc))(param_2,1);
                puStack_3c = (undefined1 *)0x879264;
                piVar6 = FUN_0081c300((int *)PTR_PTR_008173c4,'\x01',(undefined4 *)0x0);
                puStack_40 = &LAB_008792f0;
                uStack_44 = *in_FS_OFFSET;
                *in_FS_OFFSET = &uStack_44;
                puStack_48 = (undefined1 *)0x879281;
                puStack_3c = local_c + 8;
                piVar7 = FUN_00829cd0((int *)PTR_PTR_00823e9c,'\x01',extraout_ECX_03);
                puStack_4c = &LAB_008792c5;
                uStack_50 = *in_FS_OFFSET;
                *in_FS_OFFSET = &uStack_50;
                puStack_48 = local_c + 8;
                iVar3 = FUN_00874c5c((int)piVar1,extraout_EDX_02,extraout_ECX_04);
                (**(code **)(*piVar7 + 8))(piVar7,*(undefined4 *)(iVar3 + 0xc));
                (**(code **)(*piVar7 + 0x58))(piVar7,piVar6);
                *in_FS_OFFSET = uStack_50;
                puStack_48 = &LAB_008792cc;
                puStack_4c = (undefined1 *)0x8792c4;
                FUN_00803b84(piVar7);
                return;
              }
            }
          }
          puStack_3c = (undefined1 *)0x879301;
          (**(code **)(*param_2 + 0xc))(param_2,0);
          puStack_3c = (undefined1 *)0x87930f;
          (**(code **)(*param_2 + 8))(param_2,*(undefined4 *)(iVar4 + 0x10));
          puStack_3c = (undefined1 *)0x87931a;
          iVar8 = FUN_0086cd78(*(int *)(iVar4 + 0x14));
          puStack_3c = (undefined1 *)0x879329;
          (**(code **)(*param_2 + 4))(param_2,iVar8,0xc);
          puStack_3c = (undefined1 *)0x879334;
          iVar4 = FUN_0086cd78(*(int *)(iVar4 + 0x18));
          puStack_3c = (undefined1 *)0x879343;
          (**(code **)(*param_2 + 4))(param_2,iVar4,0xc);
          local_14 = local_14 + 1;
          local_2c = local_2c + -1;
        } while (local_2c != 0);
      }
      local_10 = local_10 + 1;
      local_28 = local_28 + -1;
    } while (local_28 != 0);
  }
  return;
}

