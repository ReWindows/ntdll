# ntdll

What `ntdll` looks like in every Windows build since Windows 10: its classes,
functions, types and vtables, recovered by [Windissect](https://github.com/razecrs/windissect).

46 distinct binaries so far. Each is one commit, tagged `bin-<key>`.
`windows.json` lists every Windows build and the binary it shipped.

Commits follow build numbers, not release dates. Windows 10 kept getting updates after
Windows 11 began, so a 2025 Windows 10 binary can sit before a 2021 Windows 11 one, and
neighbouring commits can be different Windows versions: compare two specific binaries
rather than reading a big diff between neighbours as one update.

Unofficial: not affiliated with or endorsed by Microsoft. This is analysis output only;
no Microsoft binaries or PDBs are stored here.

## Read it

- `headers/`: recovered C++ class headers.
- `rust/`: generated Rust bindings.
- `structure/`: everything Windissect knows, without addresses, one record per line.
  This is the part to diff.
- `layout/`: the addresses, by record.

## Compare two binaries

```sh
git diff bin-<old key> bin-<new key> -- structure headers
```

The full IR of each binary, with the evidence behind every claim, is attached to the
release of the same name. Without it, rebuild everything but the evidence from the repo:

```sh
windissect rewindows join . --without-build --out ir.json
windissect diff old.json ir.json --markdown-out changes.md
```

Binaries and PDBs come from Microsoft's symbol server, found through
[Winbindex](https://winbindex.m417z.com) by m417z.

## Binaries

| binary | first shipped in | analysis |
| --- | --- | ---: |
| `1436497999-B9A5AE37F693422C89FBF6471E0FC5F5-1` | Windows 10.0.10240.0 | 3 |
| `1460180961-1AD6854996C04B35A904135B4CCB0903-1` | Windows 10.0.10240.17071 | 3 |
| `1473221402-0E07F675CE814DB8A7E88DFBC1399D18-1` | Windows 10.0.10240.17113 | 3 |
| `1477372182-5CB6B49ADC8A4669873C2D739B3A30A7-1` | Windows 10.0.10240.17190 | 3 |
| `1504583075-BBB90EE045214C84ADC2F5B76D5D15CD-1` | Windows 10.0.10240.17609 | 3 |
| `1505794383-5A52013A4EFC492BA4E1E23438981A31-1` | Windows 10.0.10240.17643 | 3 |
| `1527671655-B1C6CDE2EE6F4F9BA3BE3F1BC59E05A7-1` | Windows 10.0.10240.17889 | 3 |
| `1540438498-568850A7C80E432BA5C54C7D25957F3B-1` | Windows 10.0.10240.18036 | 3 |
| `1580186814-E120D95AFEFA48F8B48A85BB63D1AFEF-1` | Windows 10.0.10240.18486 | 3 |
| `1583309141-19C86951CCF14D60841C97251D956E11-1` | Windows 10.0.10240.18519 | 3 |
| `1585631689-409961A8EB98439C975423BD43C75FC5-1` | Windows 10.0.10240.18545 | 3 |
| `1617871221-327C43D8A0364A4CB3438CF8E515A36C-1` | Windows 10.0.10240.18906 | 3 |
| `1625488663-3D79C91DB2DA451FA0867F3C7B651CB1-1` | Windows 10.0.10240.19003 | 3 |
| `1633411925-0C109C0173044C0780EF7E1CB634C472-1` | Windows 10.0.10240.19086 | 3 |
| `1641359255-8B21A175DA1344E68834034DAA6B46A2-1` | Windows 10.0.10240.19177 | 3 |
| `1646196402-24704EA9963D4EF89DF7A21F057DA24E-1` | Windows 10.0.10240.19235 | 3 |
| `1664804512-FE73C4A4A0E74A1B82022691D9CF8C02-1` | Windows 10.0.10240.19507 | 3 |
| `1685593809-74245F3FFB5147B1B7895EDD8049AB84-1` | Windows 10.0.10240.19983 | 3 |
| `1696536979-445CD1B4D6D4416BB95882F10CC99C0B-1` | Windows 10.0.10240.20232 | 3 |
| `1700535264-D74B6FF0B7F443FAB0FD5F664BC3FFF4-1` | Windows 10.0.10240.20345 | 3 |
| `1709019077-050DC277F75042CAA1565F3F67439287-1` | Windows 10.0.10240.20526 | 3 |
| `1717730195-4FCB7D0481F9486D814CA6C315241F19-1` | Windows 10.0.10240.20680 | 3 |
| `1722580786-5AF99574A0D4487E87996D14214819CB-1` | Windows 10.0.10240.20751 | 3 |
| `1723699391-B6CFB30C16824B2786827B38A1048A1E-1` | Windows 10.0.10240.20766 | 3 |
| `1726719648-210CE2BE5F4F4F5182FD1C355597E271-1` | Windows 10.0.10240.20796 | 3 |
| `1733983578-2CE71D519AD14FE39EAD36C279A747D9-1` | Windows 10.0.10240.20890 | 3 |
| `1759929928-7EEDE291F17944A49973FDF8B6A6C6B5-1` | Windows 10.0.10240.21161 | 3 |
| `1446171027-4E4F50879F8345499DAE85935D2391CE-1` | Windows 10.0.10586.0 | 3 |
| `1461383915-BDAB16703FB64772AA5FE54FEBDE6F3F-1` | Windows 10.0.10586.494 | 3 |
| `1477370657-EBACFB2C299D49E1BFDC3EB3F9E6B219-1` | Windows 10.0.10586.679 | 3 |
| `1504584150-B5E4B02337644E71839020B9D4678529-1` | Windows 10.0.10586.1106 | 3 |
| `1468635058-14038280D5874084A519E4D4C4D6EC41-1` | Windows 10.0.14393.0 | 3 |
| `1470453572-771D1BD6E3A14886BFD2B35BD61961C3-1` | Windows 10.0.14393.82 | 3 |
| `1471668743-B7803D0EC5D54691BDF74A72B4988B40-1` | Windows 10.0.14393.105 | 3 |
| `1473956145-41C94DD545BD4FCBA2E8F404185B97DC-1` | Windows 10.0.14393.222 | 3 |
| `1476502322-77A5329C3B1E425FAA9519DA285D8DA7-1` | Windows 10.0.14393.351 | 3 |
| `1478081586-BC08E2B7EBB349A18DCE18BE9AA6660E-1` | Windows 10.0.14393.447 | 3 |
| `1478854783-4E0AC1E0213F4DB5BE3D07B0A54565C0-1` | Windows 10.0.14393.479 | 3 |
| `1498026832-A0A33E76C1CC49A4914D0B2DC8F9255A-1` | Windows 10.0.14393.1378 | 3 |
| `1499835309-4A71B509A35941A796F5B86F1AD38F53-1` | Windows 10.0.14393.1532 | 3 |
| `1504759870-9E47088A32754925B127035E16E949C4-1` | Windows 10.0.14393.1715 | 3 |
| `1522726418-3FED89B476364D33AA918AE74196DAF2-1` | Windows 10.0.14393.2214 | 3 |
| `1524893867-8463EF204D8442109E958122826399BF-1` | Windows 10.0.14393.2273 | 3 |
| `1528436251-EFECF65136264C7990B20A12E941D1C5-1` | Windows 10.0.14393.2312 | 3 |
| `1528763948-442EB67E19304E5B93447CB6A9341C16-1` | Windows 10.0.14393.2339 | 3 |
| `1533614550-3D4FD82A19E449F0B08EB897EA4406EC-1` | Windows 10.0.14393.2430 | 3 |
