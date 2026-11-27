// 00801f10 FUN_00801f10 size=74

void FUN_00801f10(void)

{
  if (0 < (int)DAT_008c5618) {
    if ((int)DAT_008c5618 < 0xc) {
      DAT_008c55c4 = 7;
    }
    else {
      *DAT_008c561c = DAT_008c5618 | 2;
      FUN_00801ce4((int)(DAT_008c561c + 1));
      DAT_008c561c = (uint *)0x0;
      DAT_008c5618 = 0;
    }
  }
  return;
}

