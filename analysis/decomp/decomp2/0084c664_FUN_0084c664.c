// 0084c664 FUN_0084c664 size=1176

void FUN_0084c664(int param_1,char param_2)

{
  undefined1 *puVar1;
  char cVar2;
  bool bVar3;
  int iVar4;
  undefined4 uVar5;
  int *piVar6;
  uint uVar7;
  int iVar8;
  PCNZCH pCVar9;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  undefined4 extraout_ECX_04;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  int iVar10;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar11;
  undefined4 uStack_70;
  undefined1 *puStack_6c;
  undefined1 *puStack_68;
  undefined4 uStack_64;
  undefined1 *puStack_60;
  undefined1 *puStack_5c;
  int local_4c;
  byte *local_48;
  undefined4 *local_44;
  byte *local_40;
  int local_3c;
  int local_38;
  undefined4 *local_34;
  undefined *local_30;
  undefined4 local_2c;
  int *local_24;
  undefined1 local_1e;
  char local_1d;
  int local_1c;
  int *local_18;
  int local_14;
  int *local_10;
  int *local_c;
  undefined4 local_8;
  
  puStack_5c = (undefined1 *)((int)register0x00000010 + -4);
  local_4c = 0;
  local_48 = (byte *)0x0;
  local_44 = (undefined4 *)0x0;
  local_40 = (byte *)0x0;
  local_30 = (undefined *)0x0;
  local_34 = (undefined4 *)0x0;
  local_38 = 0;
  local_8 = 0;
  local_1c = 0;
  puStack_60 = &LAB_0084cb03;
  uStack_64 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_64;
  local_1e = 0;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  local_1d = param_2;
  if (param_2 == '\0') {
    if ((*(byte *)(param_1 + 0x1c) & 0x10) == 0) {
      puStack_68 = (undefined1 *)0x84c6b8;
      cVar2 = FUN_0084ccb8(param_1);
      puVar1 = puStack_5c;
      if (cVar2 != '\0') goto LAB_0084c6c0;
    }
    *in_FS_OFFSET = uStack_64;
    puStack_5c = &LAB_0084cb0a;
    puStack_60 = (undefined1 *)0x84cae5;
    FUN_00804958(&local_4c,4);
    puStack_60 = (undefined1 *)0x84caf2;
    FUN_00804958(&local_38,3);
    puStack_60 = (undefined1 *)0x84cafa;
    FUN_00804934(&local_1c);
    puStack_60 = (undefined1 *)0x84cb02;
    FUN_00804934(&local_8);
    return;
  }
LAB_0084c6c0:
  puStack_5c = puVar1;
  puStack_68 = (undefined1 *)0x84c6ce;
  FUN_008049cc(&local_8,(int)PTR_s_1234567890ABCDEFGHIJKLMNOPQRSTUV_008c2c64);
  local_10 = (int *)0x0;
  local_18 = (int *)0x0;
  local_24 = (int *)0x0;
  local_c = (int *)0x0;
  local_14 = 0;
  puStack_6c = &LAB_0084cac4;
  uStack_70 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_70;
  puStack_68 = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = (int *)FUN_00803b54((int *)PTR_PTR_00817058,'\x01',extraout_ECX);
  local_18 = (int *)FUN_00803b54((int *)PTR_PTR_00817058,'\x01',extraout_ECX_00);
  local_24 = (int *)FUN_00803b54((int *)PTR_PTR_00817058,'\x01',extraout_ECX_01);
  local_c = (int *)FUN_00803b54((int *)PTR_PTR_00817058,'\x01',extraout_ECX_02);
  iVar4 = FUN_0084baa4(param_1);
  if (-1 < iVar4 + -1) {
    iVar10 = 0;
    local_3c = iVar4;
    do {
      iVar4 = FUN_0084bab4(param_1,iVar10);
      uVar11 = *(char *)(iVar4 + 0x3e) == '\0';
      if (!(bool)uVar11) {
        iVar4 = FUN_0084bab4(param_1,iVar10);
        FUN_00804d40(*(uint **)(iVar4 + 0x30),(uint *)&DAT_0084cb1c);
        if (!(bool)uVar11) {
          iVar4 = FUN_0084bab4(param_1,iVar10);
          if (*(int *)(iVar4 + 0x30) != 0) {
            iVar4 = FUN_0084bab4(param_1,iVar10);
            FUN_0084e55c(*(int *)(iVar4 + 0x30),(int *)&local_40);
            FUN_008088b8(local_40,(int *)&local_30);
            if (local_30 == (undefined *)0x0) {
              uVar5 = FUN_0084bab4(param_1,iVar10);
              iVar4 = FUN_0084bab4(param_1,iVar10);
              (**(code **)(*local_24 + 100))(local_24,0,*(undefined4 *)(iVar4 + 0x30),uVar5);
            }
            else {
              pCVar9 = FUN_0080d05c(local_30,PTR_s_1234567890ABCDEFGHIJKLMNOPQRSTUV_008c2c64);
              if (pCVar9 != (PCNZCH)0x0) {
                bVar3 = FUN_0084c450(local_30,extraout_EDX,extraout_ECX_03,
                                     (int)register0x00000010 + -4);
                if (!bVar3) {
                  iVar4 = FUN_0084bab4(param_1,iVar10);
                  piVar6 = (int *)(iVar4 + 0x30);
                  iVar4 = FUN_0084bab4(param_1,iVar10);
                  FUN_0084e4c8(*(undefined4 **)(iVar4 + 0x30),(int *)&local_44);
                  FUN_00804988(piVar6,local_44);
                  uVar5 = FUN_0084bab4(param_1,iVar10);
                  iVar4 = FUN_0084bab4(param_1,iVar10);
                  (**(code **)(*local_24 + 100))(local_24,0,*(undefined4 *)(iVar4 + 0x30),uVar5);
                }
              }
            }
          }
        }
      }
      iVar10 = iVar10 + 1;
      local_3c = local_3c + -1;
    } while (local_3c != 0);
  }
  FUN_008049cc(&local_38,local_8);
  iVar4 = (**(code **)(*local_24 + 0x14))();
  if (-1 < iVar4 + -1) {
    local_3c = iVar4;
    do {
      FUN_008049cc(&local_8,local_38);
      (**(code **)(*local_18 + 8))(local_18,local_24);
      (**(code **)(*local_10 + 0x44))();
      iVar4 = (**(code **)(*local_18 + 0x14))();
      iVar4 = iVar4 + -1;
      if (-1 < iVar4) {
        do {
          (**(code **)(*local_18 + 0xc))(local_18,iVar4,&local_34);
          iVar10 = 1;
          while( true ) {
            iVar8 = FUN_00804bf4((int)local_34);
            if (iVar8 < iVar10) break;
            uVar7 = (uint)*(byte *)((int)local_34 + iVar10 + -1);
            if (((byte)PTR_DAT_008c40dc[(int)uVar7 >> 3] >> (uVar7 & 7) & 1) == 0) {
              FUN_00804e54((int)local_34,iVar10,1,(int *)&local_48);
              FUN_008088b8(local_48,(int *)&local_30);
              bVar3 = FUN_0084c450(local_30,extraout_EDX_00,extraout_ECX_04,
                                   (int)register0x00000010 + -4);
              if (bVar3) {
                if (PTR_DAT_008c4104[0xc] == '\0') {
                  FUN_00804edc((undefined4 *)&DAT_0084cb28,(int *)&local_34,iVar10);
                }
                else {
                  FUN_0084c504((int *)&local_34,local_30,iVar10);
                }
                uVar5 = (**(code **)(*local_18 + 0x18))(local_18,iVar4);
                (**(code **)(*local_10 + 0x3c))(local_10,local_34,uVar5);
                (**(code **)(*local_18 + 0x48))(local_18,iVar4);
                break;
              }
            }
            else {
              iVar10 = iVar10 + 1;
            }
            iVar10 = iVar10 + 1;
          }
          iVar4 = iVar4 + -1;
        } while (iVar4 != -1);
      }
      iVar4 = (**(code **)(*local_10 + 0x14))();
      if (local_14 < iVar4) {
        FUN_0084c480();
      }
      iVar4 = (**(code **)(*local_18 + 0x14))();
      if (iVar4 < 1) break;
      iVar4 = (**(code **)(*local_18 + 0x14))();
      if (-1 < iVar4 + -1) {
        iVar10 = 0;
        do {
          uVar5 = (**(code **)(*local_18 + 0x18))(local_18,iVar10);
          local_2c = (**(code **)(*local_24 + 0x5c))(local_24,uVar5);
          iVar8 = (**(code **)(*local_24 + 0x14))();
          (**(code **)(*local_24 + 0x70))(local_24,local_2c,iVar8 + -1);
          iVar10 = iVar10 + 1;
          iVar4 = iVar4 + -1;
        } while (iVar4 != 0);
      }
      local_3c = local_3c + -1;
    } while (local_3c != 0);
  }
  if (local_14 == 0) {
    FUN_0084c480();
  }
  iVar4 = (**(code **)(*local_c + 0x14))();
  local_1e = 0 < iVar4;
  iVar4 = (**(code **)(*local_c + 0x14))();
  if (-1 < iVar4 + -1) {
    iVar10 = 0;
    local_3c = iVar4;
    do {
      (**(code **)(*local_c + 0xc))(local_c,iVar10,&local_34);
      if (PTR_DAT_008c4104[0xc] != '\0') {
        pCVar9 = FUN_0080d05c(&DAT_0084cb28,(undefined *)local_34);
        if ((pCVar9 == (PCNZCH)0x0) && (local_1c != 0)) {
          pCVar9 = FUN_0080d05c(&DAT_0084cb28,(undefined *)local_34);
          if (pCVar9 == (PCNZCH)0x0) {
            piVar6 = &local_4c;
            iVar4 = FUN_00804bf4(local_1c);
            FUN_00804e54(local_1c,iVar4,1,piVar6);
            FUN_0084c504((int *)&local_34,local_4c,0);
            iVar4 = FUN_00804bf4(local_1c);
            FUN_00804e94(&local_1c,iVar4,1);
          }
        }
      }
      iVar4 = (**(code **)(*local_c + 0x18))(local_c,iVar10);
      FUN_00804988((int *)(iVar4 + 0x30),local_34);
      iVar10 = iVar10 + 1;
      local_3c = local_3c + -1;
    } while (local_3c != 0);
  }
  *in_FS_OFFSET = uStack_70;
  puStack_68 = (undefined1 *)0x84cacb;
  puStack_6c = (undefined1 *)0x84caab;
  FUN_00803b84(local_c);
  puStack_6c = (undefined1 *)0x84cab3;
  FUN_00803b84(local_24);
  puStack_6c = (undefined1 *)0x84cabb;
  FUN_00803b84(local_18);
  puStack_6c = (undefined1 *)0x84cac3;
  FUN_00803b84(local_10);
  return;
}

