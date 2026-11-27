// 008144b8 FUN_008144b8 size=1018

undefined1 FUN_008144b8(VARIANTARG *param_1,VARIANTARG *param_2,int param_3)

{
  ushort uVar1;
  VARTYPE VVar2;
  char cVar3;
  undefined1 uVar4;
  undefined4 uVar5;
  int iVar6;
  uint uVar7;
  undefined4 unaff_ESI;
  int *in_FS_OFFSET;
  int iStackY_48;
  VARIANTARG *pVStackY_44;
  VARIANTARG *pVVar8;
  VARIANTARG *pVVar9;
  _union_2683 local_2c;
  int *local_1c;
  int *local_18;
  VARTYPE local_12;
  VARTYPE local_10;
  undefined1 local_d;
  int local_c;
  VARIANTARG *local_8;
  
  pVVar8 = (VARIANTARG *)((int)register0x00000010 + -4);
  pVVar9 = (VARIANTARG *)((int)register0x00000010 + -4);
  local_d = 1;
  uVar1 = (param_1->n1).n2.vt;
  local_c = param_3;
  local_8 = param_2;
  if ((uVar1 & 0xfff) < 0x10f) {
    if (uVar1 == 0) {
      uVar5 = FUN_008140f8('\x01','\0');
      local_d = (undefined1)uVar5;
    }
    else if (uVar1 == 1) {
      local_d = FUN_0081410c('\x02','\0',param_3);
    }
    else {
      iVar6 = FUN_00815094(CONCAT22((short)((uint)param_2 >> 0x10),(param_2->n1).n2.vt),&local_1c);
      if ((char)iVar6 == '\0') {
        FUN_0080f3e4();
      }
      else {
        cVar3 = (**(code **)(*local_1c + 4))(local_1c,param_1,0xb);
        if (cVar3 == '\0') {
          VariantInit((VARIANTARG *)&local_2c.n2);
          pVStackY_44 = (VARIANTARG *)*in_FS_OFFSET;
          *in_FS_OFFSET = (int)&pVStackY_44;
          iStackY_48 = 0x814619;
          FUN_00810174((VARIANTARG *)&local_2c.n2,local_8,(VARIANTARG *)(uint)(param_1->n1).n2.vt);
          if ((local_2c.n2.vt & 0xfff) != (param_1->n1).n2.vt) {
            iStackY_48 = 0x81462b;
            FUN_0080f2f4();
          }
          iStackY_48 = 0x814638;
          uVar7 = FUN_0081432c(param_1,(VARIANTARG *)&local_2c.n2,local_c);
          local_d = (undefined1)uVar7;
          *in_FS_OFFSET = (int)pVStackY_44;
          uVar4 = FUN_0080fb80((VARIANTARG *)&local_2c.n2,pVStackY_44,pVVar8);
          return uVar4;
        }
        if ((param_1->n1).n2.vt != local_10) {
          VariantInit((VARIANTARG *)&local_2c.n2);
          pVVar8 = (VARIANTARG *)&LAB_008145c3;
          pVStackY_44 = (VARIANTARG *)*in_FS_OFFSET;
          *in_FS_OFFSET = (int)&pVStackY_44;
          iStackY_48 = 0x814574;
          FUN_00810174((VARIANTARG *)&local_2c.n2,param_1,(VARIANTARG *)(uint)local_10);
          if ((local_2c.n2.vt & 0xfff) != local_10) {
            iStackY_48 = 0x814587;
            FUN_0080f2f4();
          }
          iStackY_48 = local_c;
          uVar7 = (**(code **)(*local_1c + 0x34))(local_1c,&local_2c,local_8);
          local_d = (&DAT_008c2374)[(uVar7 & 0x7f) + local_c * 2];
          *in_FS_OFFSET = iStackY_48;
          pVStackY_44 = (VARIANTARG *)0x8145c2;
          uVar4 = FUN_0080fb80((VARIANTARG *)&local_2c.n2,iStackY_48,pVVar8);
          return uVar4;
        }
        uVar7 = (**(code **)(*local_1c + 0x34))(local_1c,param_1,local_8);
        local_d = (&DAT_008c2374)[(uVar7 & 0x7f) + local_c * 2];
      }
    }
  }
  else {
    VVar2 = (param_2->n1).n2.vt;
    if (VVar2 == 0) {
      uVar5 = FUN_008140f8('\0','\x01');
      local_d = (undefined1)uVar5;
    }
    else if (VVar2 == 1) {
      local_d = FUN_0081410c('\0','\x02',param_3);
    }
    else {
      iVar6 = FUN_00815094(CONCAT22((short)((uint)unaff_ESI >> 0x10),uVar1),&local_18);
      if ((char)iVar6 == '\0') {
        FUN_0080f3e4();
      }
      else {
        cVar3 = (**(code **)(*local_18 + 8))(local_18,local_8,0xb);
        if (cVar3 == '\0') {
          uVar1 = (local_8->n1).n2.vt;
          if ((uVar1 & 0xfff) < 0x10f) {
            VariantInit((VARIANTARG *)&local_2c.n2);
            pVStackY_44 = (VARIANTARG *)*in_FS_OFFSET;
            *in_FS_OFFSET = (int)&pVStackY_44;
            iStackY_48 = 0x8147ab;
            FUN_00810174((VARIANTARG *)&local_2c.n2,param_1,(VARIANTARG *)(uint)(local_8->n1).n2.vt)
            ;
            if ((local_8->n1).n2.vt != local_2c.n2.vt) {
              iStackY_48 = 0x8147bc;
              FUN_0080f2f4();
            }
            iStackY_48 = 0x8147ca;
            uVar7 = FUN_0081432c((VARIANTARG *)&local_2c.n2,local_8,local_c);
            local_d = (undefined1)uVar7;
            *in_FS_OFFSET = (int)pVStackY_44;
            uVar4 = FUN_0080fb80((VARIANTARG *)&local_2c.n2,pVStackY_44,pVVar9);
            return uVar4;
          }
          iVar6 = FUN_00815094(CONCAT22((short)((uint)local_8 >> 0x10),uVar1),&local_1c);
          if ((char)iVar6 == '\0') {
            FUN_0080f3e4();
          }
          else {
            cVar3 = (**(code **)(*local_1c + 4))(local_1c,param_1,0xb);
            if (cVar3 == '\0') {
              FUN_0080f3e4();
            }
            else {
              if ((param_1->n1).n2.vt != local_10) {
                pVStackY_44 = (VARIANTARG *)0x814832;
                VariantInit((VARIANTARG *)&local_2c.n2);
                pVStackY_44 = (VARIANTARG *)&LAB_00814899;
                iStackY_48 = *in_FS_OFFSET;
                *in_FS_OFFSET = (int)&iStackY_48;
                FUN_00810174((VARIANTARG *)&local_2c.n2,param_1,(VARIANTARG *)(uint)local_10);
                if (local_2c.n2.vt != local_10) {
                  FUN_0080f2f4();
                }
                iVar6 = local_c;
                uVar7 = (**(code **)(*local_1c + 0x34))(local_1c,&local_2c,local_8);
                pVVar8 = pVStackY_44;
                local_d = (&DAT_008c2374)[(uVar7 & 0x7f) + local_c * 2];
                *in_FS_OFFSET = iVar6;
                pVStackY_44 = (VARIANTARG *)0x8148cc;
                iStackY_48 = 0x814898;
                uVar4 = FUN_0080fb80((VARIANTARG *)&local_2c.n2,iVar6,pVVar8);
                return uVar4;
              }
              pVStackY_44 = (VARIANTARG *)0x8148b1;
              uVar7 = (**(code **)(*local_1c + 0x34))(local_1c,param_1,local_8);
              local_d = (&DAT_008c2374)[(uVar7 & 0x7f) + local_c * 2];
            }
          }
        }
        else {
          if ((local_8->n1).n2.vt != local_12) {
            VariantInit((VARIANTARG *)&local_2c.n2);
            pVVar8 = (VARIANTARG *)&LAB_00814741;
            pVStackY_44 = (VARIANTARG *)*in_FS_OFFSET;
            *in_FS_OFFSET = (int)&pVStackY_44;
            iStackY_48 = 0x8146f7;
            FUN_00810174((VARIANTARG *)&local_2c.n2,local_8,(VARIANTARG *)(uint)local_12);
            if (local_2c.n2.vt != local_12) {
              iStackY_48 = 0x814706;
              FUN_0080f2f4();
            }
            iStackY_48 = local_c;
            uVar7 = (**(code **)(*local_18 + 0x34))(local_18,param_1,&local_2c);
            local_d = (&DAT_008c2374)[(uVar7 & 0x7f) + local_c * 2];
            *in_FS_OFFSET = iStackY_48;
            pVStackY_44 = (VARIANTARG *)0x814740;
            uVar4 = FUN_0080fb80((VARIANTARG *)&local_2c.n2,iStackY_48,pVVar8);
            return uVar4;
          }
          uVar7 = (**(code **)(*local_18 + 0x34))(local_18,param_1,local_8);
          local_d = (&DAT_008c2374)[(uVar7 & 0x7f) + local_c * 2];
        }
      }
    }
  }
  return local_d;
}

