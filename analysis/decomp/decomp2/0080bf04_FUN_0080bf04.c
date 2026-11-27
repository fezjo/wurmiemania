// 0080bf04 FUN_0080bf04 size=458

void FUN_0080bf04(undefined4 *param_1,int *param_2)

{
  char cVar1;
  bool bVar2;
  LCID LVar3;
  uint uVar4;
  int iVar5;
  int extraout_ECX;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  byte **ppbVar7;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 *local_18;
  undefined4 *local_14;
  undefined4 *local_10;
  byte *local_c;
  undefined4 local_8;
  
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = (byte *)0x0;
  local_10 = (undefined4 *)0x0;
  local_14 = (undefined4 *)0x0;
  local_18 = (undefined4 *)0x0;
  puStack_2c = &LAB_0080c0ce;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  iVar6 = 1;
  FUN_00804934(param_2);
  ppbVar7 = &local_c;
  LVar3 = GetThreadLocale();
  FUN_0080bbcc(LVar3,0x1009,(undefined4 *)&DAT_0080c0e4,(int *)ppbVar7);
  uVar4 = FUN_00808d80(local_c,1,extraout_ECX);
  if (uVar4 - 3 < 3) {
    while (iVar5 = FUN_00804bf4((int)param_1), iVar6 <= iVar5) {
      uVar4 = (uint)*(byte *)((int)param_1 + iVar6 + -1);
      if ((*(byte *)((int)&DAT_008c213c + ((int)uVar4 >> 3)) >> (uVar4 & 7) & 1) == 0) {
        iVar5 = FUN_00809428((char *)((int)param_1 + iVar6 + -1),"gg",2);
        if (iVar5 == 0) {
          FUN_00804bfc(param_2,(undefined4 *)&DAT_0080c0f4);
          iVar6 = iVar6 + 1;
        }
        else {
          iVar5 = FUN_00809428((char *)((int)param_1 + iVar6 + -1),"yyyy",4);
          if (iVar5 == 0) {
            FUN_00804bfc(param_2,(undefined4 *)&DAT_0080c108);
            iVar6 = iVar6 + 3;
          }
          else {
            iVar5 = FUN_00809428((char *)((int)param_1 + iVar6 + -1),"yy",2);
            if (iVar5 == 0) {
              FUN_00804bfc(param_2,(undefined4 *)&DAT_0080c11c);
              iVar6 = iVar6 + 1;
            }
            else {
              cVar1 = *(char *)((int)param_1 + iVar6 + -1);
              if ((cVar1 == 'Y') || (cVar1 == 'y')) {
                FUN_00804bfc(param_2,(undefined4 *)&LAB_0080c128);
              }
              else {
                FUN_00804b1c((int *)&local_18,
                             CONCAT31((int3)((uint)extraout_EDX_00 >> 8),
                                      *(undefined1 *)((int)param_1 + iVar6 + -1)));
                FUN_00804bfc(param_2,local_18);
              }
            }
          }
        }
        iVar6 = iVar6 + 1;
      }
      else {
        local_8 = FUN_0080cfa0((undefined *)param_1,iVar6);
        FUN_00804e54((int)param_1,iVar6,local_8,(int *)&local_14);
        FUN_00804bfc(param_2,local_14);
        iVar6 = iVar6 + local_8;
      }
    }
  }
  else {
    if ((DAT_008c5744 == 4) || (DAT_008c5744 - 0x11U < 2)) {
      bVar2 = true;
    }
    else {
      bVar2 = false;
    }
    if (bVar2) {
      for (; iVar5 = FUN_00804bf4((int)param_1), iVar6 <= iVar5; iVar6 = iVar6 + 1) {
        cVar1 = *(char *)((int)param_1 + iVar6 + -1);
        if ((cVar1 != 'G') && (cVar1 != 'g')) {
          FUN_00804b1c((int *)&local_10,
                       CONCAT31((int3)((uint)extraout_EDX >> 8),
                                *(undefined1 *)((int)param_1 + iVar6 + -1)));
          FUN_00804bfc(param_2,local_10);
        }
      }
    }
    else {
      FUN_00804988(param_2,param_1);
    }
  }
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_0080c0d5;
  puStack_2c = (undefined1 *)0x80c0cd;
  FUN_00804958((int *)&local_18,4);
  return;
}

