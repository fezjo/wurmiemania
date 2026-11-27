// 0082bc9c FUN_0082bc9c size=95

void FUN_0082bc9c(void)

{
  BYTE BVar1;
  int iVar2;
  byte bVar3;
  
  bVar3 = 0;
  iVar2 = MulDiv(8,DAT_008c5894,0x48);
  DAT_008c24f4 = -iVar2;
  if (PTR_DAT_008c4104[0xc] != '\0') {
    BVar1 = FUN_0082bc58();
    if (BVar1 == 0x80) {
      s_MS_Sans_Serif_008c24fb[0] = (char)DAT_0082bcfc;
      s_MS_Sans_Serif_008c24fb[1] = DAT_0082bcfc._1_1_;
      s_MS_Sans_Serif_008c24fb[2] = DAT_0082bcfc._2_1_;
      s_MS_Sans_Serif_008c24fb[3] = DAT_0082bcfc._3_1_;
      *(undefined4 *)(s_MS_Sans_Serif_008c24fb + (uint)bVar3 * -8 + 4) =
           (&DAT_0082bd00)[(uint)bVar3 * -2];
      *(undefined4 *)(s_MS_Sans_Serif_008c24fb + (uint)bVar3 * -8 + (uint)bVar3 * -8 + 8) =
           (&DAT_0082bd04)[(uint)bVar3 * -2 + (uint)bVar3 * -2];
      *(undefined4 *)
       (s_MS_Sans_Serif_008c24fb + (uint)bVar3 * -8 + (uint)bVar3 * -8 + 8 +
       ((uint)bVar3 * -2 + 1) * 4) =
           (&DAT_0082bd04 + (uint)bVar3 * -2 + (uint)bVar3 * -2)[(uint)bVar3 * -2 + 1];
      iVar2 = MulDiv(9,DAT_008c5894,0x48);
      DAT_008c24f4 = -iVar2;
      DAT_008c24fa = 0x80;
    }
  }
  return;
}

