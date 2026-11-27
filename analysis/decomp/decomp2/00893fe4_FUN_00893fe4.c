// 00893fe4 FUN_00893fe4 size=618

void FUN_00893fe4(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined *puVar2;
  undefined4 uVar3;
  undefined4 *puVar4;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_EDX;
  int iVar5;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  float10 in_ST4;
  float10 in_ST5;
  float10 in_ST6;
  float10 in_ST7;
  float10 fVar7;
  undefined *puStack_bc;
  undefined1 *puStack_b8;
  undefined1 *puStack_b4;
  undefined4 uStack_b0;
  undefined4 uStack_ac;
  float local_78 [16];
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c [3];
  float local_20;
  undefined4 local_1c;
  int *local_18;
  int *local_14;
  int local_10;
  undefined4 local_c;
  int local_8;
  
  if (*(int *)(param_1 + 0xc) != 0) {
    local_c = param_3;
    local_8 = param_1;
    glPushAttrib();
    glPushMatrix();
    if (*(int *)(*(int *)(local_8 + 0xc) + 0x7c) != 0) {
      FUN_0087ed98(local_8);
      glLoadMatrixf();
    }
    glDisable();
    glDisable();
    glDisable();
    glBlendFunc();
    glEnable();
    glDepthFunc();
    uVar3 = extraout_ECX;
    if (*(char *)(*(int *)(local_8 + 0xc) + 0x80) != '\0') {
      uStack_ac = 0x894086;
      glDepthMask();
      uVar3 = extraout_ECX_00;
    }
    local_10 = *(int *)(*(int *)(local_8 + 0xc) + 100);
    if (1 < local_10) {
      local_14 = FUN_0086ab7c((int *)PTR_PTR_00869af0,'\x01',uVar3);
      local_18 = (int *)FUN_00803b54((int *)PTR_PTR_008169f4,'\x01',extraout_ECX_01);
      if (-1 < local_10 + -1) {
        iVar5 = 0;
        iVar6 = local_10;
        do {
          iVar1 = *(int *)(*(int *)(local_8 + 0xc) + 0x34);
          FUN_0085fde8();
          uStack_ac = 0x8940f0;
          fVar7 = in_ST7;
          FUN_0086ac04(local_14,extraout_EDX,extraout_ECX_02,(float)in_ST0);
          FUN_00819188(local_18,iVar1 + iVar5 * 0x2c);
          iVar5 = iVar5 + 1;
          iVar6 = iVar6 + -1;
          in_ST0 = in_ST1;
          in_ST1 = in_ST2;
          in_ST2 = in_ST3;
          in_ST3 = in_ST4;
          in_ST4 = in_ST5;
          in_ST5 = in_ST6;
          in_ST6 = in_ST7;
          in_ST7 = fVar7;
        } while (iVar6 != 0);
      }
      iVar6 = local_10 + -1;
      uStack_ac = 0x894112;
      FUN_00869c34(0,iVar6,(int)local_14,local_18);
      uStack_ac = 0xba6;
      uStack_b0 = 0x894120;
      glGetFloatv();
      uStack_b0 = 1;
      puStack_b4 = (undefined1 *)0x894127;
      uVar3 = glGenLists();
      puStack_b8 = &LAB_0089421d;
      puStack_bc = (undefined *)*in_FS_OFFSET;
      *in_FS_OFFSET = &puStack_bc;
      puStack_b4 = (undefined1 *)(local_2c + 10);
      local_1c = uVar3;
      glNewList();
      FUN_00893b5c(*(int *)(local_8 + 0xc),*(int *)(*(int *)(local_8 + 0xc) + 0x6c) + 0x18,local_78)
      ;
      glEndList();
      glPushMatrix();
      local_38 = *(undefined4 *)PTR_DAT_008c3dac;
      local_34 = *(undefined4 *)(PTR_DAT_008c3dac + 4);
      local_30 = *(undefined4 *)(PTR_DAT_008c3dac + 8);
      FUN_0085f9e4(local_2c,(undefined4 *)(*(int *)(*(int *)(local_8 + 0xc) + 0x68) + 0x18));
      if (-1 < iVar6) {
        do {
          puVar4 = (undefined4 *)FUN_00819334(local_18,iVar6);
          glTranslatef();
          FUN_0085f938(&local_38,puVar4);
          local_20 = ((float)puVar4[8] * (float)puVar4[9]) / ((float)puVar4[10] * (float)puVar4[10])
          ;
          glColor4fv();
          glCallList();
          iVar6 = iVar6 + -1;
        } while (iVar6 != -1);
      }
      glPopMatrix();
      puVar2 = puStack_bc;
      *in_FS_OFFSET = uVar3;
      puStack_bc = &DAT_00894224;
      glDeleteLists(local_1c,uVar3,puVar2,local_1c,1);
      return;
    }
    if (*(char *)(*(int *)(local_8 + 0xc) + 0x80) != '\0') {
      uStack_ac = 0x89424a;
      glDepthMask();
    }
    uStack_ac = 0x894254;
    glDepthFunc();
    uStack_ac = 0x894259;
    glPopMatrix();
    uStack_ac = 0x89425e;
    glPopAttrib();
  }
  return;
}

