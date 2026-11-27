// 0085a660 FUN_0085a660 size=902

void FUN_0085a660(int param_1,int *param_2)

{
  char cVar1;
  undefined1 uVar2;
  int *piVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  DWORD extraout_ECX_03;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined4 *in_FS_OFFSET;
  byte bVar6;
  int aiStackY_1860 [1512];
  undefined4 uStack_ac;
  undefined1 *puStack_a8;
  undefined1 *puStack_a4;
  undefined4 *local_94;
  int local_90;
  int local_8c;
  undefined4 local_88;
  LONG local_84;
  int aiStack_80 [3];
  tagRECT local_74;
  undefined4 local_64;
  undefined *local_60;
  int local_5c;
  int local_58;
  undefined4 local_54;
  int local_50;
  tagRECT local_4c;
  int local_3c;
  undefined4 local_38;
  UINT local_34;
  UINT local_30;
  LPCSTR local_2c;
  undefined4 local_28;
  char local_21;
  tagPOINT local_20;
  int local_18;
  int local_14;
  POINT local_10;
  int local_8;
  
  bVar6 = 0;
  local_90 = 0;
  local_94 = (undefined4 *)0x0;
  local_10.x = *param_2;
  local_10.y = param_2[1];
  puStack_a4 = (undefined1 *)0x85a692;
  local_8 = param_1;
  FUN_008052cc((int)&local_64,(int)PTR_DAT_00850438);
  puStack_a8 = &LAB_0085a9e6;
  uStack_ac = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_ac;
  *(undefined1 *)(local_8 + 0x58) = 0;
  puStack_a4 = (undefined1 *)(aiStack_80 + 0x1f);
  if ((*(char *)(local_8 + 0x88) != '\0') &&
     (puStack_a4 = (undefined1 *)(aiStack_80 + 0x1f), *(int *)(local_8 + 0x60) != 0)) {
    puStack_a4 = (undefined1 *)(aiStack_80 + 0x1f);
    cVar1 = FUN_008507f0();
    if (cVar1 != '\0') {
      piVar3 = FUN_00838968(&local_10,CONCAT31((int3)((uint)extraout_EDX >> 8),1));
      iVar4 = thunk_FUN_00857e3d((int)piVar3);
      if (iVar4 == *(int *)(local_8 + 0x60)) {
        local_64 = *(undefined4 *)(local_8 + 0x60);
        local_5c = local_10.x;
        local_58 = local_10.y;
        iVar4 = FUN_0085a400();
        local_58 = local_58 + iVar4;
        local_54 = FUN_008571fc();
        local_50 = *(int *)(local_8 + 0x5c);
        FUN_00839a5c(*(int *)(local_8 + 0x60),&local_84);
        local_4c.left = local_84;
        piVar3 = (int *)((int)&local_4c + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 8);
        *(int *)((int)&local_4c + (uint)bVar6 * -8 + 4) = aiStack_80[(uint)bVar6 * -2];
        *piVar3 = aiStack_80[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 1];
        piVar3[(uint)bVar6 * -2 + 1] =
             (aiStack_80 + (uint)bVar6 * -2 + (uint)bVar6 * -2 + 1)[(uint)bVar6 * -2 + 1];
        (**(code **)(**(int **)(local_8 + 0x60) + 0x40))(*(int **)(local_8 + 0x60),&local_18);
        local_20.x = 0;
        local_20.y = 0;
        piVar3 = *(int **)(*(int *)(local_8 + 0x60) + 0x30);
        if (piVar3 == (int *)0x0) {
          piVar3 = *(int **)(local_8 + 0x60);
          uVar5 = FUN_00803d10(piVar3,(int)PTR_LAB_008364a4);
          if (((char)uVar5 != '\0') && (piVar3[100] != 0)) {
            ClientToScreen((HWND)piVar3[100],&local_20);
          }
        }
        else {
          (**(code **)(*piVar3 + 0x40))(piVar3,&local_20);
        }
        OffsetRect(&local_4c,local_20.x - local_18,local_20.y - local_14);
        FUN_00839c00(*(int **)(local_8 + 0x60),&local_10.x,&local_8c);
        local_3c = local_8c;
        local_38 = local_88;
        FUN_00857e00(*(int *)(local_8 + 0x60),(int *)&local_94);
        FUN_008371dc(local_94,&local_90);
        FUN_008049cc((int *)&local_2c,local_90);
        local_34 = 0;
        local_30 = *(UINT *)(local_8 + 0x74);
        local_60 = PTR_PTR_008c2d50;
        local_28 = 0;
        iVar4 = FUN_0083b254(*(int *)(local_8 + 0x60),0xb030,0,&local_64);
        local_21 = iVar4 == 0;
        uVar5 = extraout_ECX;
        if (((bool)local_21) && (*(short *)(local_8 + 0x132) != 0)) {
          (**(code **)(local_8 + 0x130))
                    (*(undefined4 *)(local_8 + 0x134),&local_2c,&local_21,&local_64);
          uVar5 = extraout_ECX_00;
        }
        if ((local_21 == '\0') || (*(int *)(local_8 + 0x60) == 0)) {
          uVar2 = 0;
        }
        else {
          uVar2 = 1;
        }
        *(undefined1 *)(local_8 + 0x58) = uVar2;
        if ((*(char *)(local_8 + 0x58) != '\0') && (local_2c != (LPCSTR)0x0)) {
          FUN_0085a554(local_60,local_8,uVar5,(int)(aiStack_80 + 0x1f));
          (**(code **)(**(int **)(local_8 + 0x84) + 0x70))
                    (*(int **)(local_8 + 0x84),*(undefined1 *)(*(int *)(local_8 + 0x60) + 0x5f));
          (**(code **)(**(int **)(local_8 + 0x84) + 0xd8))
                    (*(int **)(local_8 + 0x84),local_54,local_2c,&local_74,local_28);
          OffsetRect(&local_74,local_5c,local_58);
          cVar1 = FUN_00803d80(*(int **)(local_8 + 0x84),extraout_EDX_00,extraout_ECX_01);
          if (cVar1 != '\0') {
            iVar4 = FUN_0085a5b4(local_2c,extraout_EDX_01,extraout_ECX_02,(int)(aiStack_80 + 0x1f));
            local_74.left = local_74.left - (iVar4 + 5);
            local_74.right = local_74.right - (iVar4 + 5);
          }
          FUN_00839bd4(*(int **)(local_8 + 0x60),&local_4c.left,&local_8c);
          *(int *)(local_8 + 100) = local_8c;
          *(undefined4 *)(local_8 + 0x68) = local_88;
          FUN_00839bd4(*(int **)(local_8 + 0x60),&local_4c.right,&local_8c);
          *(int *)(local_8 + 0x6c) = local_8c;
          *(undefined4 *)(local_8 + 0x70) = local_88;
          FUN_0083a24c(*(int *)(local_8 + 0x84),local_50);
          uVar5 = (**(code **)(**(int **)(local_8 + 0x84) + 0xd4))
                            (*(int **)(local_8 + 0x84),&local_74,local_2c,local_28);
          FUN_00857f4c(uVar5,extraout_EDX_02,extraout_ECX_03);
          if ((int)local_34 < 1) {
            FUN_0085a1d0(local_8,local_30,1);
          }
          else {
            FUN_0085a1d0(local_8,local_34,0);
          }
          goto LAB_0085a9ba;
        }
      }
    }
  }
  if ((int)local_34 < 1) {
    FUN_0085a3c8(local_8);
  }
  else {
    FUN_0085a1d0(local_8,local_34,0);
  }
LAB_0085a9ba:
  *in_FS_OFFSET = uStack_ac;
  puStack_a4 = &LAB_0085a9ed;
  puStack_a8 = (undefined1 *)0x85a9d7;
  FUN_00804958((int *)&local_94,2);
  puStack_a8 = (undefined1 *)0x85a9e5;
  FUN_0080539c((int)&local_64,(int)PTR_DAT_00850438);
  return;
}

