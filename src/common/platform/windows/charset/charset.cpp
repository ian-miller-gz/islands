// SPDX-License-Identifier: AGPL-3.0-or-later

asm(R"(
  .section .rsrc,"dr"
  .balign 4
  .long 0, 0, 0
  .short 0, 1
  .long 24, 0x80000000 + 24
  .long 0, 0, 0
  .short 0, 1
  .long 1, 0x80000000 + 48
  .long 0, 0, 0
  .short 0, 1
  .long 0, 72
  .rva charset_opens
  .long charset_closes - charset_opens, 0, 0
charset_opens:
  .ascii "<assembly xmlns=\"urn:schemas-microsoft-com:asm.v1\" "
  .ascii "manifestVersion=\"1.0\">"
  .ascii "<application xmlns=\"urn:schemas-microsoft-com:asm.v3\">"
  .ascii "<windowsSettings><activeCodePage "
  .ascii "xmlns=\"http://schemas.microsoft.com/SMI/2019/WindowsSettings\">"
  .ascii "UTF-8</activeCodePage></windowsSettings></application></assembly>"
charset_closes:
  .text
)");
