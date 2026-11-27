// 00809712 FUN_00809712 size=489

ulonglong * FUN_00809712(undefined1 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 *puVar1;
  float10 fVar2;
  int iVar3;
  ulonglong uVar4;
  byte bVar5;
  ulonglong *puVar6;
  undefined4 uVar7;
  uint3 uVar10;
  int iVar8;
  ulonglong *puVar9;
  char cVar11;
  short sVar12;
  uint uVar13;
  uint extraout_ECX;
  undefined3 uVar14;
  char cVar15;
  uint uVar16;
  undefined2 uVar17;
  int unaff_EBP;
  byte *pbVar18;
  byte *pbVar19;
  code *pcVar20;
  float10 fVar21;
  float10 fVar22;
  float10 fVar23;
  ulonglong auStackY_410 [128];
  
  uVar13 = CONCAT31((int3)((uint)param_3 >> 8),param_1) & 0xffffffdf;
  uVar7 = 1;
  iVar8 = *(int *)(unaff_EBP + -0xc);
  if (*(int *)(unaff_EBP + 8) < iVar8) goto LAB_0080977f;
  *(int *)(unaff_EBP + -0xc) = *(int *)(unaff_EBP + -0xc) + 1;
  puVar1 = (undefined4 *)(*(int *)(unaff_EBP + 0xc) + iVar8 * 8);
  puVar9 = (ulonglong *)*puVar1;
  cVar15 = (char)uVar13;
  uVar10 = (uint3)((uint)puVar9 >> 8);
                    /* WARNING (jumptable): Sanity check requires truncation of jumptable */
                    /* WARNING: Could not find normalized switch variable to match jumptable */
  switch(*(undefined1 *)(puVar1 + 1)) {
  case 0:
    pbVar19 = (byte *)(unaff_EBP + -0x59);
    uVar16 = *(uint *)(unaff_EBP + -0x24);
    if (0x10 < uVar16) {
      uVar16 = 0;
    }
    uVar14 = (undefined3)(uVar13 >> 8);
    cVar11 = '\0';
    if (cVar15 != 'D') {
      cVar11 = '\x10';
      uVar14 = 0;
      if (cVar15 != 'X') {
        cVar11 = '\n';
        uVar14 = 0;
        if (cVar15 != 'U') break;
      }
    }
    uVar13 = CONCAT31(uVar14,cVar11);
    pbVar18 = pbVar19;
    if (cVar11 == '\0') {
      if ((int)puVar9 < 0) {
        uVar7 = FUN_00808bd2(-(int)puVar9,uVar16);
        *(undefined1 *)(unaff_EBP + -0x5a) = 0x2d;
        return (ulonglong *)CONCAT31((int3)((uint)uVar7 >> 8),0x2d);
      }
      uVar13 = 10;
    }
    do {
      puVar6 = (ulonglong *)((uint)puVar9 / uVar13);
      pbVar18 = pbVar18 + -1;
      cVar15 = (char)((uint)puVar9 % uVar13);
      bVar5 = cVar15 + 0x30;
      if (0x39 < bVar5) {
        bVar5 = cVar15 + 0x37;
      }
      *pbVar18 = bVar5;
      puVar9 = puVar6;
    } while (puVar6 != (ulonglong *)0x0);
    iVar8 = uVar16 - ((int)pbVar19 - (int)pbVar18);
    puVar9 = (ulonglong *)0x0;
    if ((uint)((int)pbVar19 - (int)pbVar18) <= uVar16 && iVar8 != 0) {
      puVar9 = (ulonglong *)0x30;
      iVar3 = -iVar8;
      while (iVar8 = iVar8 + -1, iVar8 != 0) {
        (pbVar18 + iVar3)[iVar8] = 0x30;
      }
      pbVar18[iVar3] = 0x30;
    }
    return puVar9;
  case 2:
    if (cVar15 == 'S') {
      return puVar9;
    }
    break;
  case 3:
    uVar7 = 0;
    goto LAB_008098cc;
  case 4:
    if (cVar15 != 'S') break;
    uVar4 = *puVar9;
    puVar9 = (ulonglong *)CONCAT31(uVar10,(byte)uVar4);
    uVar13 = (uint)(byte)uVar4;
    goto LAB_00809881;
  case 5:
    if (cVar15 == 'P') {
      puVar9 = (ulonglong *)FUN_00808bbc((uint)puVar9,8,0x10);
      return puVar9;
    }
    break;
  case 6:
    if (cVar15 == 'S') {
      puVar6 = (ulonglong *)((uint)uVar10 << 8);
      iVar8 = *(int *)(unaff_EBP + -0x24);
      if (iVar8 != 0) {
        do {
          if (iVar8 == 0) {
            return puVar6;
          }
          iVar8 = iVar8 + -1;
          uVar4 = *puVar9;
          puVar9 = (ulonglong *)((int)puVar9 + 1);
        } while ((byte)uVar4 != 0);
      }
      return puVar6;
    }
    break;
  case 10:
    pcVar20 = FUN_00804b5c;
    goto LAB_00809850;
  case 0xb:
    if (cVar15 != 'S') break;
    puVar6 = puVar9;
    goto LAB_0080987a;
  case 0xc:
    uVar7 = 0x100;
LAB_008098cc:
    uVar17 = (undefined2)uVar7;
    uVar14 = (undefined3)((uint)uVar7 >> 8);
    if ((cVar15 == 'G') || (uVar17 = (undefined2)CONCAT31(uVar14,1), cVar15 == 'E')) {
      uVar16 = *(uint *)(unaff_EBP + -0x24);
      uVar13 = 3;
      if (0x12 < uVar16) {
        uVar16 = 0xf;
      }
    }
    else {
      uVar17 = (undefined2)CONCAT31(uVar14,2);
      if ((cVar15 != 'F') && (uVar17 = (undefined2)CONCAT31(uVar14,3), cVar15 != 'N')) {
        if (cVar15 != 'M') break;
        uVar17 = (undefined2)CONCAT31(uVar14,4);
      }
      uVar16 = 0x12;
      uVar13 = *(uint *)(unaff_EBP + -0x24);
      if ((0x12 < uVar13) && (uVar13 = 2, cVar15 == 'M')) {
        uVar13 = (uint)DAT_008c5688;
      }
    }
    puVar9 = (ulonglong *)
             FUN_00809af8((undefined1 *)(unaff_EBP + -0x69),puVar9,(char)((ushort)uVar17 >> 8),
                          uVar13,uVar16,(byte)uVar17);
    return puVar9;
  case 0xd:
    if (cVar15 != 'S') break;
    if ((ushort)*puVar9 < 2) {
      return puVar9;
    }
    puVar9 = (ulonglong *)FUN_008095b8(unaff_EBP + -0x10);
    puVar6 = *(ulonglong **)(unaff_EBP + -0x10);
    goto LAB_0080987a;
  case 0xf:
    pcVar20 = FUN_00804bbc;
LAB_00809850:
    if (cVar15 != 'S') break;
    (*(pcVar20 + *(int *)(unaff_EBP + -4)))(unaff_EBP + -0x14,puVar9);
    puVar9 = *(ulonglong **)(unaff_EBP + -0x14);
    puVar6 = puVar9;
LAB_0080987a:
    if (puVar6 == (ulonglong *)0x0) {
      return puVar9;
    }
    uVar13 = *(uint *)((int)puVar6 + -4);
LAB_00809881:
    if (*(uint *)(unaff_EBP + -0x24) < uVar13) {
      return puVar9;
    }
    return puVar9;
  case 0x10:
    goto switchD_00809732_caseD_10;
  }
  do {
    uVar7 = 0;
LAB_0080977f:
    iVar8 = FUN_0080993f(uVar7);
    puVar9 = (ulonglong *)
             FUN_00809560(iVar8,*(byte **)(unaff_EBP + -0x18),
                          *(int *)(unaff_EBP + -0x28) - (int)*(byte **)(unaff_EBP + -0x18));
    uVar13 = extraout_ECX;
switchD_00809732_caseD_10:
    uVar16 = *(uint *)(unaff_EBP + -0x24);
    if (0x20 < uVar16) {
      uVar16 = 0;
    }
    cVar11 = (char)uVar13;
    uVar14 = (undefined3)(uVar13 >> 8);
    cVar15 = '\0';
    if (cVar11 == 'D') break;
    cVar15 = '\x10';
    uVar14 = 0;
    if (cVar11 == 'X') break;
    cVar15 = '\n';
    uVar14 = 0;
  } while (cVar11 != 'U');
  sVar12 = (short)CONCAT31(uVar14,cVar15);
  if ((cVar15 == '\0') && (sVar12 = 10, (*puVar9 & 0x8000000000000000) != 0)) {
    puVar9 = (ulonglong *)FUN_00808c5c(auStackY_410 + 0x81,uVar16,10);
    *(undefined1 *)(unaff_EBP + -0x4a) = 0x2d;
    return puVar9;
  }
  fVar2 = (float10)1;
  if ((*puVar9 & 0x8000000000000000) == 0) {
    fVar23 = (float10)(longlong)*puVar9;
  }
  else {
    fVar23 = (float10)0x7fffffffffffffff + fVar2 + (float10)(*puVar9 & 0x7fffffffffffffff);
  }
  fVar21 = (float10)sVar12;
  pbVar19 = (byte *)(unaff_EBP + -0x49);
  do {
    pbVar19 = pbVar19 + -1;
    fVar22 = fVar23 - (float10)(unkint10)(fVar23 / fVar21) * fVar21;
    fVar23 = fVar23 / fVar21;
    cVar15 = (char)(short)ROUND(fVar22);
    bVar5 = cVar15 + 0x30;
    if (0x39 < bVar5) {
      bVar5 = cVar15 + 0x37;
    }
    *pbVar19 = bVar5;
    puVar9 = (ulonglong *)
             CONCAT22((short)((uint)puVar9 >> 0x10),
                      (ushort)(fVar23 < fVar2) << 8 | (ushort)(NAN(fVar23) || NAN(fVar2)) << 10 |
                      (ushort)(fVar23 == fVar2) << 0xe);
  } while (fVar23 >= fVar2);
  ffree(fVar2);
  ffree(fVar23);
  ffree(fVar21);
  ffree(fVar23);
  uVar13 = (unaff_EBP + -0x49) - (int)pbVar19;
  iVar8 = uVar16 - uVar13;
  if (uVar13 <= uVar16 && iVar8 != 0) {
    iVar3 = -iVar8;
    puVar9 = (ulonglong *)CONCAT31((int3)((uint)puVar9 >> 8),0x30);
    while (iVar8 = iVar8 + -1, iVar8 != 0) {
      (pbVar19 + iVar3)[iVar8] = 0x30;
    }
    pbVar19[iVar3] = 0x30;
  }
  return puVar9;
}

