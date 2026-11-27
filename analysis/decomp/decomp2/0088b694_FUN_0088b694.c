// 0088b694 FUN_0088b694 size=2224

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0088b694(int param_1,undefined2 param_2)

{
  undefined4 uVar1;
  int iVar2;
  undefined1 auVar3 [10];
  undefined1 auVar4 [10];
  undefined1 auVar5 [10];
  undefined1 auVar6 [10];
  undefined1 auVar7 [10];
  undefined1 auVar8 [10];
  byte bVar9;
  undefined4 uVar10;
  int iVar11;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 uVar12;
  undefined4 extraout_ECX_03;
  undefined4 extraout_ECX_04;
  undefined4 extraout_ECX_05;
  undefined4 extraout_ECX_06;
  undefined4 extraout_ECX_07;
  undefined4 extraout_ECX_08;
  undefined4 extraout_ECX_09;
  undefined4 extraout_ECX_10;
  undefined4 extraout_ECX_11;
  undefined4 extraout_ECX_12;
  undefined4 uVar13;
  undefined4 extraout_ECX_13;
  undefined4 extraout_ECX_14;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  int iVar14;
  bool bVar15;
  undefined1 in_ST0 [10];
  float10 in_ST1;
  float10 fVar16;
  float10 fVar17;
  float10 in_ST2;
  float10 in_ST3;
  undefined2 uStack_158;
  undefined4 uStack_150;
  undefined4 uStack_14c;
  undefined2 uStack_148;
  int iStack_13c;
  undefined2 uStack_138;
  undefined2 uStack_136;
  undefined2 uStack_134;
  undefined6 uStack_11c;
  undefined2 uStack_116;
  undefined2 uStack_114;
  undefined1 auStack_100 [4];
  undefined1 auStack_fc [12];
  undefined1 auStack_f0 [10];
  undefined1 auStack_e0 [4];
  undefined1 auStack_dc [12];
  undefined1 auStack_d0 [10];
  undefined1 auStack_c0 [10];
  undefined1 auStack_b0 [10];
  undefined4 uStack_a0;
  undefined4 uStack_9c;
  undefined2 uStack_98;
  undefined2 uStack_96;
  undefined2 uStack_94;
  undefined4 uStack_8c;
  undefined4 uStack_88;
  undefined2 uStack_84;
  undefined4 uStack_80;
  int iStack_7c;
  undefined4 uStack_78;
  float fStack_74;
  float fStack_70;
  float fStack_6c;
  float fStack_68;
  float fStack_64;
  float fStack_60;
  float fStack_5c;
  float afStack_58 [2];
  float fStack_50;
  float fStack_4c;
  float fStack_48;
  float fStack_44;
  int iStack_34;
  float fStack_30;
  int iStack_24;
  
  bVar15 = *(char *)(param_1 + 0x99) != '\0';
  glPushAttrib();
  if (!bVar15) {
    FUN_0086ee34(iRam00000064);
  }
  iStack_24 = (int)*(char *)(param_1 + 0xac);
  FUN_008616ac();
  iStack_24 = (int)*(char *)(param_1 + 0xad);
  FUN_008616ac();
  iStack_13c = (int)((unkuint10)in_ST1 >> 0x20);
  uStack_138 = (undefined2)((unkuint10)in_ST1 >> 0x40);
  FUN_008616ac();
  FUN_008616ac();
  uStack_11c = (undefined6)((unkuint10)in_ST3 >> 0x20);
  fVar16 = (in_ST3 - in_ST2) / (float10)*(int *)(param_1 + 0xa4);
  auStack_100 = SUB104(fVar16,0);
  auStack_fc._0_6_ = SUB106((unkuint10)fVar16 >> 0x20,0);
  fVar16 = ((float10)in_ST0 - in_ST1) / (float10)*(int *)(param_1 + 0xa8);
  glPushMatrix();
  uVar13 = *(undefined4 *)(param_1 + 0xa0);
  uVar1 = *(undefined4 *)(param_1 + 0xa0);
  iVar2 = *(int *)(param_1 + 0xa0);
  uVar10 = glScalef();
  uStack_158 = 8;
  uVar12 = extraout_ECX;
  uStack_78 = (float)CONCAT22(uStack_78._2_2_,(undefined2)uStack_78);
  uStack_9c = uVar13;
  if ((*(char *)(param_1 + 0xac) < 'Z') &&
     (iVar11 = CONCAT31((int3)((uint)uVar10 >> 8),*(undefined1 *)(param_1 + 0xb2)) + -1,
     bVar9 = (byte)iVar11, uStack_78 = (float)CONCAT22(uStack_78._2_2_,(undefined2)uStack_78),
     bVar9 < 2)) {
    glBegin(CONCAT31((int3)((uint)iVar11 >> 8),bVar9 - 2));
    auVar5._4_4_ = uVar13;
    auVar5._0_4_ = uVar1;
    auVar5._8_2_ = 8;
    FUN_00861750((undefined1 (*) [10])auStack_100,&auStack_f0,extraout_ECX_00,auVar5);
    (**(code **)PTR_DAT_008c3b80)();
    if (bVar15) {
      glNormal3f();
    }
    else {
      glNormal3f();
    }
    if (*(char *)(param_1 + 0xb2) == '\x01') {
      glVertex3f();
      uVar12 = extraout_ECX_01;
    }
    else {
      glVertex3f();
      fStack_60 = *(float *)PTR_DAT_008c3ec0;
      fStack_5c = *(float *)(PTR_DAT_008c3ec0 + 4);
      afStack_58[0] = *(float *)(PTR_DAT_008c3ec0 + 8);
      uVar12 = extraout_ECX_02;
      if (!bVar15) {
        fStack_5c = -fStack_5c;
      }
    }
    fStack_74 = (float)in_ST3;
    uStack_98 = 8;
    uStack_a0 = uVar1;
    if (-1 < *(int *)(param_1 + 0xa4)) {
      iStack_7c = *(int *)(param_1 + 0xa4) + 1;
      do {
        auVar3._4_4_ = uStack_9c;
        auVar3._0_4_ = uStack_a0;
        auVar3._8_2_ = uStack_98;
        FUN_00861750((undefined1 (*) [10])auStack_e0,&auStack_d0,uVar12,auVar3);
        uStack_78 = (float)((float10)CONCAT64(auStack_dc._0_6_,auStack_e0) * fVar16);
        fStack_70 = (float)((float10)auStack_d0 * fVar16);
        if (*(char *)(param_1 + 0xb2) == '\x01') {
          FUN_00860704((float *)PTR_DAT_008c3ec0,(float *)&uStack_78,&fStack_60);
          if (!bVar15) {
            FUN_008604f4(&fStack_60);
          }
        }
        (**(code **)PTR_DAT_008c3b80)();
        glNormal3fv();
        glVertex3fv();
        fVar17 = in_ST2 + (float10)CONCAT28(uStack_98,CONCAT44(uStack_9c,uStack_a0));
        uStack_a0 = SUB104(fVar17,0);
        uStack_9c = (undefined4)((unkuint10)fVar17 >> 0x20);
        uStack_98 = (undefined2)((unkuint10)fVar17 >> 0x40);
        iStack_7c = iStack_7c + -1;
        uVar12 = extraout_ECX_03;
      } while (iStack_7c != 0);
    }
    glEnd();
    uVar12 = extraout_ECX_04;
  }
  uStack_96 = 0;
  fVar17 = (float10)CONCAT28(param_2,(ulonglong)CONCAT24(8,uVar13)) -
           (float10)CONCAT28(uStack_114,CONCAT26(uStack_116,uStack_11c));
  uStack_8c = SUB104(fVar17,0);
  uStack_88 = (undefined4)((unkuint10)fVar17 >> 0x20);
  uStack_84 = (undefined2)((unkuint10)fVar17 >> 0x40);
  fStack_6c = _DAT_0088bf48 / (float)*(int *)(param_1 + 0xa4);
  fStack_30 = *(float *)(param_1 + 0xa8);
  fStack_68 = _DAT_0088bf48 / (float)(int)fStack_30;
  iVar11 = (int)fStack_30 + -1;
  uStack_9c = uVar13;
  uStack_98 = uStack_158;
  uStack_94 = param_2;
  if (-1 < iVar11) {
    fStack_5c = 0.0;
    afStack_58[0] = fStack_30;
    do {
      iStack_7c = iStack_13c;
      uStack_78._0_2_ = uStack_138;
      uStack_78._2_2_ = uStack_136;
      fStack_74 = (float)CONCAT22(fStack_74._2_2_,uStack_134);
      auVar7._4_2_ = uStack_98;
      auVar7._0_4_ = uStack_9c;
      auVar7._6_2_ = uStack_96;
      auVar7._8_2_ = uStack_94;
      FUN_00861750((undefined1 (*) [10])auStack_fc,(undefined1 (*) [10])(auStack_f0 + 4),uVar12,
                   auVar7);
      auVar8._4_2_ = (short)uStack_88;
      auVar8._0_4_ = uStack_8c;
      auVar8._6_2_ = (short)((uint)uStack_88 >> 0x10);
      auVar8._8_2_ = uStack_84;
      FUN_00861750((undefined1 (*) [10])auStack_dc,(undefined1 (*) [10])(auStack_d0 + 4),
                   extraout_ECX_05,auVar8);
      fStack_50 = (float)(float10)CONCAT46(auStack_fc._6_4_,auStack_fc._0_6_);
      fStack_44 = (float)(float10)CONCAT46(auStack_dc._6_4_,auStack_dc._0_6_);
      fStack_64 = _DAT_0088bf48 - (float)(int)fStack_5c * fStack_68;
      fStack_30 = (float)((int)fStack_5c + 1);
      fStack_60 = _DAT_0088bf48 - (float)(int)fStack_30 * fStack_68;
      glBegin();
      if (-1 < *(int *)(param_1 + 0xa4)) {
        iVar11 = *(int *)(param_1 + 0xa4) + 1;
        iVar14 = 0;
        uVar13 = extraout_ECX_06;
        do {
          auVar6._4_4_ = iStack_7c;
          auVar6._0_4_ = uStack_80;
          auVar6._8_2_ = (undefined2)uStack_78;
          FUN_00861750(&auStack_c0,&auStack_b0,uVar13,auVar6);
          afStack_58[0] = (float)((float10)auStack_c0 * (float10)auStack_f0);
          fStack_4c = (float)((float10)auStack_c0 * (float10)auStack_d0);
          fStack_50 = (float)((float10)auStack_b0 * (float10)auStack_f0);
          fStack_44 = (float)((float10)auStack_b0 * (float10)auStack_d0);
          fStack_74 = (float)iVar14 * fStack_70;
          iStack_34 = iVar14;
          (**(code **)PTR_DAT_008c3b80)();
          if (bVar15) {
            glNormal3fv();
          }
          else {
            FUN_008604bc(&fStack_60,&fStack_48);
            glNormal3fv();
          }
          glVertex3fv();
          (**(code **)PTR_DAT_008c3b80)();
          if (bVar15) {
            glNormal3fv();
          }
          else {
            FUN_008604bc(&fStack_64,afStack_58);
            glNormal3fv();
          }
          glVertex3fv();
          fVar17 = fVar16 + (float10)CONCAT28((undefined2)uStack_78,CONCAT44(iStack_7c,uStack_80));
          uStack_80 = SUB104(fVar17,0);
          iStack_7c = (int)((unkuint10)fVar17 >> 0x20);
          uStack_78._0_2_ = (undefined2)((unkuint10)fVar17 >> 0x40);
          iVar14 = iVar14 + 1;
          iVar11 = iVar11 + -1;
          uVar13 = extraout_ECX_07;
        } while (iVar11 != 0);
      }
      glEnd();
      uStack_9c = uStack_8c;
      uStack_98 = (undefined2)uStack_88;
      uStack_96 = (undefined2)((uint)uStack_88 >> 0x10);
      iVar11 = CONCAT22(uStack_96,uStack_84);
      uStack_94 = uStack_84;
      fVar17 = (float10)CONCAT28(uStack_84,CONCAT44(uStack_88,uStack_8c)) -
               (float10)CONCAT28(uStack_114,CONCAT26(uStack_116,uStack_11c));
      uStack_8c = SUB104(fVar17,0);
      uStack_88 = (undefined4)((unkuint10)fVar17 >> 0x20);
      uStack_84 = (undefined2)((unkuint10)fVar17 >> 0x40);
      fStack_5c = (float)((int)fStack_5c + 1);
      afStack_58[0] = (float)((int)afStack_58[0] + -1);
      uVar12 = extraout_ECX_08;
    } while (afStack_58[0] != 0.0);
  }
  if ((-0x5a < *(char *)(param_1 + 0xad)) &&
     (iVar11 = CONCAT31((int3)((uint)iVar11 >> 8),*(undefined1 *)(param_1 + 0xb3)) + -1,
     bVar9 = (byte)iVar11, bVar9 < 2)) {
    glBegin(CONCAT31((int3)((uint)iVar11 >> 8),bVar9 - 2));
    uStack_148 = in_ST0._8_2_;
    uStack_14c = in_ST0._4_4_;
    uStack_150 = in_ST0._0_4_;
    FUN_00861750((undefined1 (*) [10])auStack_100,&auStack_f0,extraout_ECX_09,in_ST0);
    (**(code **)PTR_DAT_008c3b80)();
    if (bVar15) {
      glNormal3f();
    }
    else {
      glNormal3f();
    }
    if (*(char *)(param_1 + 0xb3) == '\x01') {
      glVertex3f();
      uVar13 = extraout_ECX_10;
    }
    else {
      glVertex3f();
      if (bVar15) {
        fStack_60 = *(float *)PTR_DAT_008c3ec0;
        fStack_5c = *(float *)(PTR_DAT_008c3ec0 + 4);
        afStack_58[0] = *(float *)(PTR_DAT_008c3ec0 + 8);
        uVar13 = extraout_ECX_11;
      }
      else {
        FUN_0085fa3c(&fStack_60,extraout_EDX,extraout_ECX_11,0,0xbf800000,0);
        uVar13 = extraout_ECX_12;
      }
    }
    fStack_74 = (float)in_ST3;
    uStack_a0 = uStack_150;
    uStack_9c = uStack_14c;
    uStack_98 = uStack_148;
    if (-1 < *(int *)(param_1 + 0xa4)) {
      iStack_7c = *(int *)(param_1 + 0xa4) + 1;
      do {
        auVar4._4_4_ = uStack_9c;
        auVar4._0_4_ = uStack_a0;
        auVar4._8_2_ = uStack_98;
        FUN_00861750((undefined1 (*) [10])auStack_e0,&auStack_d0,uVar13,auVar4);
        uStack_78 = (float)((float10)CONCAT64(auStack_dc._0_6_,auStack_e0) * fVar16);
        fStack_70 = (float)((float10)auStack_d0 * fVar16);
        if (*(char *)(param_1 + 0xb2) == '\x01') {
          FUN_0085f908(&fStack_50,extraout_EDX_00,extraout_ECX_13,0,0xbf800000,0);
          FUN_00860704(&fStack_50,(float *)&uStack_78,&fStack_60);
          if (!bVar15) {
            FUN_008604f4(&fStack_60);
          }
        }
        (**(code **)PTR_DAT_008c3b80)();
        glNormal3fv();
        glVertex3fv();
        fVar17 = (float10)CONCAT28(uStack_98,CONCAT44(uStack_9c,uStack_a0)) - in_ST2;
        uStack_a0 = SUB104(fVar17,0);
        uStack_9c = (undefined4)((unkuint10)fVar17 >> 0x20);
        uStack_98 = (undefined2)((unkuint10)fVar17 >> 0x40);
        iStack_7c = iStack_7c + -1;
        uVar13 = extraout_ECX_14;
      } while (iStack_7c != 0);
    }
    glEnd();
  }
  if (!bVar15) {
    FUN_0086ee34(*(int *)(iVar2 + 0x5c));
  }
  glPopMatrix();
  glPopAttrib();
  return;
}

