// 0088db50 FUN_0088db50 size=868

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0088db50(int *param_1,int param_2,int param_3,char param_4,float *param_5)

{
  byte bVar1;
  float10 fVar2;
  int iVar3;
  int iVar4;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 uVar5;
  undefined1 *extraout_ECX_02;
  undefined1 *extraout_ECX_03;
  undefined1 *extraout_ECX_04;
  undefined1 *puVar6;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 uVar7;
  undefined4 extraout_EDX_02;
  undefined4 extraout_EDX_03;
  undefined4 extraout_EDX_04;
  undefined4 extraout_EDX_05;
  undefined4 extraout_EDX_06;
  undefined4 extraout_EDX_07;
  undefined4 extraout_EDX_08;
  int iVar8;
  float10 in_ST0;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  float10 in_ST4;
  float10 in_ST5;
  float10 in_ST6;
  float10 fVar9;
  float10 in_ST7;
  float10 fVar10;
  undefined4 *puVar11;
  undefined4 *puVar12;
  float fVar13;
  float local_3c;
  float local_38;
  float local_2c;
  float local_28;
  float local_24;
  undefined4 local_20 [2];
  undefined4 local_18 [2];
  int local_10;
  int *local_c;
  int local_8;
  
  puVar11 = local_18 + 5;
  puVar12 = local_18 + 5;
  local_10 = param_2;
  local_c = param_1;
  local_8 = param_3;
  iVar3 = FUN_0082819c(param_1[0xd]);
  if ((iVar3 == 0) || (local_8 == 0)) goto LAB_0088deab;
  if ((char)local_c[0x17] == '\0') {
    uVar5 = extraout_ECX;
    uVar7 = extraout_EDX;
    if (*(int *)(local_c[0x16] + 8) == 0) goto LAB_0088db94;
  }
  else {
LAB_0088db94:
    if ((((int *)local_c[0x16])[2] == 0) &&
       (FUN_0086e3d4((int *)local_c[0x16]), *(int *)(local_c[0x16] + 8) == 0)) {
      FUN_00804914("Assertion failure");
    }
    FUN_0086ed9c(*(int *)(local_10 + 0x5c),0,0xde1,*(int *)(local_c[0x16] + 8));
    iVar3 = FUN_0082819c(local_c[0xd]);
    uVar5 = extraout_ECX_00;
    uVar7 = extraout_EDX_00;
    if (iVar3 != 0) {
      (**(code **)(*local_c + 0x38))();
      FUN_0088d8f4();
      uVar5 = extraout_ECX_01;
      uVar7 = extraout_EDX_01;
    }
    *(undefined1 *)(local_c + 0x17) = 0;
  }
  if (param_5 == (float *)0x0) {
    FUN_0088d998(1,uVar7,uVar5,(int)(local_18 + 5));
    fVar13 = (float)in_ST0;
    fVar9 = in_ST7;
    FUN_0088da94();
    FUN_0085f9fc(&local_3c,extraout_EDX_03,puVar12,0,(float)in_ST1,fVar13);
  }
  else {
    FUN_0088d998(1,uVar7,uVar5,(int)(local_18 + 5));
    fVar13 = (float)(in_ST0 + (float10)*param_5);
    fVar9 = in_ST7;
    FUN_0088da94();
    FUN_0085f9fc(&local_3c,extraout_EDX_02,puVar11,0,(float)(in_ST1 + (float10)param_5[1]),fVar13);
  }
  local_28 = (float)-(local_c[0xf] + local_c[0x13]);
  iVar3 = FUN_0088d524((int)local_c,0x20);
  local_2c = (float)(iVar3 + local_c[0x14] + local_c[0x12]);
  fVar10 = fVar9;
  glEnable();
  glDisable();
  glEnable();
  glBlendFunc();
  FUN_0086ed9c(*(int *)(local_10 + 0x5c),0,0xde1,*(int *)(local_c[0x16] + 8));
  glTexEnvi();
  glPushAttrib();
  glColor4fv();
  glBegin();
  iVar3 = FUN_00804bf4(local_8);
  if (0 < iVar3) {
    iVar8 = 1;
    puVar6 = extraout_ECX_02;
    uVar5 = extraout_EDX_04;
    do {
      bVar1 = *(byte *)(local_8 + -1 + iVar8);
      if (0xc < bVar1) {
        if (bVar1 == 0xd) {
          do {
            if (param_5 == (float *)0x0) {
              puVar11 = local_18 + 5;
              FUN_0088d998(iVar8 + 1,uVar5,puVar6,(int)(local_18 + 5));
              puVar6 = (undefined1 *)puVar11;
              uVar5 = extraout_EDX_06;
              fVar2 = in_ST3;
              in_ST3 = in_ST4;
              in_ST4 = in_ST5;
              in_ST5 = in_ST6;
              in_ST6 = in_ST7;
              in_ST7 = fVar9;
              fVar9 = fVar10;
              fVar10 = in_ST2;
            }
            else {
              puVar11 = local_18 + 5;
              FUN_0088d998(iVar8 + 1,uVar5,puVar6,(int)(local_18 + 5));
              puVar6 = (undefined1 *)puVar11;
              uVar5 = extraout_EDX_05;
              fVar2 = in_ST3;
              in_ST3 = in_ST4;
              in_ST4 = in_ST5;
              in_ST5 = in_ST6;
              in_ST6 = in_ST7;
              in_ST7 = fVar9;
              fVar9 = fVar10;
              fVar10 = in_ST2 + (float10)*param_5;
            }
            in_ST2 = fVar2;
            local_3c = (float)fVar10;
            local_38 = local_38 + local_28;
            fVar10 = fVar9;
          } while (param_4 == '\0');
        }
        else if (0x11 < (byte)(bVar1 - 0xe)) {
          if ((byte)(bVar1 - 0xe) == 0x12) {
            local_3c = local_3c + local_2c;
            fVar10 = fVar9;
          }
          else {
            iVar4 = FUN_0088d524((int)local_c,bVar1);
            local_24 = (float)iVar4;
            puVar6 = extraout_ECX_03;
            uVar5 = extraout_EDX_07;
            fVar10 = fVar9;
            if (_DAT_0088df04 < local_24) {
              FUN_0088df34((int)local_c,bVar1,local_18,local_20);
              glTexCoord2fv();
              glVertex4fv();
              glTexCoord2f();
              glVertex2f();
              glTexCoord2fv();
              glVertex4fv();
              glTexCoord2f();
              glVertex2f();
              local_3c = (float)local_c[0x12] + local_3c + local_24;
              puVar6 = extraout_ECX_04;
              uVar5 = extraout_EDX_08;
              fVar9 = in_ST7;
              fVar10 = in_ST7;
            }
          }
        }
      }
      iVar8 = iVar8 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  glEnd();
  glPopAttrib();
  FUN_0086edc8(*(int *)(local_10 + 0x5c));
LAB_0088deab:
  return;
}

