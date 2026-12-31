# Pocket Gravity ｜ 160個の太陽系外惑星

ここに登場する惑星はすべて実在します。小さいものは月より少し大きい [Kepler-37 b](https://science.nasa.gov/photojournal/a-tiny-planet-artists-concept/) の約3,947 km、大きいものは HAT-P-67 b の約30万5,645 km。直径には約77倍の差があります。

**ゲームの区間名は、惑星が実際に回っている恒星の名前とは別です。** たとえば、最初の区間に登場する TRAPPIST-1 e は、現実には TRAPPIST-1 という恒星を回ります。ゲームでの配置、画面上の大きさや距離、惑星の色、雲、地表の模様は想像を交えた演出です。

## 見つけてみよう

- [TRAPPIST-1 の7惑星](https://science.nasa.gov/mission/webb/science-overview/science-explainers/what-is-webb-revealing-about-the-trappist-1-system/)は3区間に分かれて登場します。惑星名の末尾の文字で探せます。b は13番、c は29番、d は53番、e は1番、f は73番、g は109番、h は133番です。
- 12番の [Kepler-16 b](https://science.nasa.gov/exoplanets/other-stars-other-worlds/kepler-16-b-almost-a-real-life-tatooine/) は、2つの恒星をまとめて回る惑星です。

## 直径の読み方

惑星が恒星の前を横切ると、恒星の光がわずかに暗くなります。これをトランジットと呼びます。光が遮られる割合と恒星の大きさから惑星の半径を推定できます。[欧州宇宙機関（ESA）の解説、7ページ](https://hackanexoplanet.esa.int/wp-content/uploads/2023/03/Hack-an-exoplanet-teacher-guide_English.pdf#page=7)

表の「半径比」は地球の半径を1とした値です。ゲームの地球と同じ[半径6,371 km](https://science.nasa.gov/resource/solar-system-sizes/)を使い、**半径比 × 12,742 km** を四捨五入して直径を整数にしました。たとえば TRAPPIST-1 e は 0.920 × 12,742 ≈ 11,723 km です。

「誤差」は半径比の上側と下側の不確かさです。TRAPPIST-1 e の +0.013 / −0.012 は、直径に換算するとおよそ +166 km / −153 km です。表示の最小単位が1 kmでも、実際の大きさにはこのような幅があります。

## 大きさによる4つの描き分け

| 表の区分 | 地球に対する半径比 | ゲーム内の数 |
| --- | ---: | ---: |
| 地球型（岩石惑星に近い大きさ） | 1.25未満 | 40 |
| スーパーアース | 1.25以上、2未満 | 40 |
| 海王星型 | 2以上、6未満 | 40 |
| ガス巨星型 | 6以上 | 40 |

境界はゲームで見分けやすくするために決めました。半径だけで、岩石やガスの割合、地表や海の有無、生命が暮らせる環境かどうかは判断できません。[NASAの惑星分類の解説](https://science.nasa.gov/exoplanets/planet-types/)も参照してください。

## データの出典と選び方

2026年12月31日に [NASA Exoplanet Archive の Planetary Systems 表（PS）](https://doi.org/10.26133/NEA12)を[公式のTAPサービス](https://exoplanetarchive.ipac.caltech.edu/docs/TAP/usingTAP.html)から取得しました。表の順番はゲームの [planets.h](planets.h) と同じです。「文献」から各惑星の採用値に対応する研究を開けます。

- 惑星ごとの標準データ（`default_flag=1`）で、確認に疑義が報告された印のないもの（`pl_controv_flag=0`）を対象にしました。
- トランジットが観測されていて（`tran_flag=1`）、半径比（`pl_rade`）に上限・下限だけではない値（`pl_radelim=0`）がある4,797件を取得しました。トランジットで発見された惑星のほか、別の方法で発見され、後からトランジットも観測された惑星を含みます。
- 正負両側の誤差（`pl_radeerr1`、`pl_radeerr2`）と出典（`pl_refname`）があり、誤差がそれぞれ半径比の15%以内のものから、106の系に属する160個を選びました。名前はアーカイブの `pl_name` を使っています。質量から半径を補った値は使っていません。
- 数値は取得時点の記録です。新しい観測で標準値が変わることがあります。[使用した検索条件でCSVを取得](https://exoplanetarchive.ipac.caltech.edu/TAP/sync?query=select+pl_name%2Chostname%2Cpl_rade%2Cpl_radeerr1%2Cpl_radeerr2%2Cpl_radelim%2Cpl_refname%2Cdiscoverymethod%2Cdisc_year%2Ctran_flag%2Cpl_controv_flag%2Cpl_ratror%2Cpl_trandep%2Cpl_orbper%2Cpl_eqt%2Cpl_bmasse%2Cpl_bmassprov+from+ps+where+default_flag%3D1+and+pl_rade+is+not+null+and+pl_radelim%3D0+and+tran_flag%3D1+and+pl_controv_flag%3D0&format=csv) · [各項目の定義](https://exoplanetarchive.ipac.caltech.edu/docs/API_PS_columns.html)

NASA Exoplanet Archive は、NASAの系外惑星探査プログラムのもと、NASAとの契約によりカリフォルニア工科大学が運営しています。本作は同アーカイブのデータを利用しました。[Christiansen ほか（2025）](https://doi.org/10.3847/PSJ/ade3c2) · [アーカイブの謝辞と引用方法](https://exoplanetarchive.ipac.caltech.edu/docs/acknowledge.html)

## シリウスA の区間（52個）

| 番号 | 惑星名 | 直径の目安（km） | 半径比 | 誤差（＋ / −） | 区分 | 文献 |
| ---: | --- | ---: | ---: | ---: | --- | --- |
| 1 | TRAPPIST-1 e | 11,723 | 0.92 | +0.013 / −0.012 | 地球型 | [Agol et al. 2021](https://ui.adsabs.harvard.edu/abs/2021PSJ.....2....1A/abstract) |
| 2 | 55 Cnc e | 23,891 | 1.875 | +0.029 / −0.029 | スーパーアース | [Bourrier et al. 2018](https://ui.adsabs.harvard.edu/abs/2018A&A...619A...1B/abstract) |
| 3 | K2-18 b | 30,199 | 2.37 | +0.22 / −0.22 | 海王星型 | [Sarkis et al. 2018](https://ui.adsabs.harvard.edu/abs/2018AJ....155..257S/abstract) |
| 4 | HD 209458 b | 198,527 | 15.58051 | +0.22418 / −0.22418 | ガス巨星型 | [Stassun et al. 2017](https://ui.adsabs.harvard.edu/abs/2017AJ....153..136S/abstract) |
| 5 | Kepler-444 f | 9,442 | 0.741 | +0.041 / −0.04 | 地球型 | [Campante et al. 2015](https://ui.adsabs.harvard.edu/abs/2015ApJ...799..170C/abstract) |
| 6 | LHS 1140 b | 22,044 | 1.73 | +0.025 / −0.025 | スーパーアース | [Cadieux et al. 2024](https://ui.adsabs.harvard.edu/abs/2024ApJ...960L...3C/abstract) |
| 7 | Kepler-22 b | 26,758 | 2.1 | +0.12 / −0.12 | 海王星型 | [Bonomo et al. 2023](https://ui.adsabs.harvard.edu/abs/2023A&A...677A..33B/abstract) |
| 8 | WASP-39 b | 182,673 | 14.336311 | +0.44836 / −0.44836 | ガス巨星型 | [Mancini et al. 2018](https://ui.adsabs.harvard.edu/abs/2018A&A...613A..41M/abstract) |
| 9 | TOI-700 d | 14,590 | 1.145 | +0.032 / −0.026 | 地球型 | [Pass et al. 2026](https://ui.adsabs.harvard.edu/abs/2026AJ....172..175P/abstract) |
| 10 | Kepler-10 b | 18,731 | 1.47 | +0.03 / −0.02 | スーパーアース | [Bonomo et al. 2025](https://ui.adsabs.harvard.edu/abs/2025A&A...696A.233B/abstract) |
| 11 | GJ 1214 b | 34,824 | 2.733 | +0.033 / −0.031 | 海王星型 | [Mahajan et al. 2024](https://ui.adsabs.harvard.edu/abs/2024ApJ...963L..37M/abstract) |
| 12 | Kepler-16 b | 107,661 | 8.4493 | +0.0291 / −0.0291 | ガス巨星型 | [Doyle et al. 2011](https://ui.adsabs.harvard.edu/abs/2011Sci...333.1602D/abstract) |
| 13 | TRAPPIST-1 b | 14,220 | 1.116 | +0.014 / −0.012 | 地球型 | [Agol et al. 2021](https://ui.adsabs.harvard.edu/abs/2021PSJ.....2....1A/abstract) |
| 14 | HD 15337 b | 22,553 | 1.77 | +0.032 / −0.03 | スーパーアース | [Rosário et al. 2024](https://ui.adsabs.harvard.edu/abs/2024A&A...686A.282R/abstract) |
| 15 | GJ 436 b | 53,134 | 4.17 | +0.168 / −0.168 | 海王星型 | [Maciejewski et al. 2014](https://ui.adsabs.harvard.edu/abs/2014AcA....64..323M/abstract) |
| 16 | WASP-121 b | 248,801 | 19.52604438 | +0.06725388 / −0.06725388 | ガス巨星型 | [Sing et al. 2024](https://ui.adsabs.harvard.edu/abs/2024AJ....168..231S/abstract) |
| 17 | Kepler-37 b | 3,947 | 0.3098 | +0.0059 / −0.0076 | 地球型 | [Bonomo et al. 2023](https://ui.adsabs.harvard.edu/abs/2023A&A...677A..33B/abstract) |
| 18 | GJ 486 b | 16,424 | 1.289 | +0.019 / −0.014 | スーパーアース | [Weiner Mansfield et al. 2024](https://ui.adsabs.harvard.edu/abs/2024ApJ...975L..22W/abstract) |
| 19 | TOI-270 d | 25,484 | 2 | +0.05 / −0.05 | 海王星型 | [Kaye et al. 2022](https://ui.adsabs.harvard.edu/abs/2022MNRAS.510.5464K/abstract) |
| 20 | HD 189733 b | 161,392 | 12.66617 | +0.11209 / −0.11209 | ガス巨星型 | [Stassun et al. 2017](https://ui.adsabs.harvard.edu/abs/2017AJ....153..136S/abstract) |
| 21 | Kepler-78 b | 15,303 | 1.201 | +0.028 / −0.028 | 地球型 | [Bonomo et al. 2023](https://ui.adsabs.harvard.edu/abs/2023A&A...677A..33B/abstract) |
| 22 | Kepler-62 f | 17,966 | 1.41 | +0.07 / −0.07 | スーパーアース | [Borucki et al. 2013](https://ui.adsabs.harvard.edu/abs/2013Sci...340..587B/abstract) |
| 23 | Kepler-10 c | 30,007 | 2.355 | +0.022 / −0.022 | 海王星型 | [Bonomo et al. 2025](https://ui.adsabs.harvard.edu/abs/2025A&A...696A.233B/abstract) |
| 24 | KELT-9 b | 276,509 | 21.70058664 | +0.52682209 / −0.52682209 | ガス巨星型 | [Borsa et al. 2019](https://ui.adsabs.harvard.edu/abs/2019A&A...631A..34B/abstract) |
| 25 | GJ 367 b | 9,378 | 0.736 | +0.035 / −0.035 | 地球型 | [Lee et al. 2026](https://ui.adsabs.harvard.edu/abs/2026arXiv260618355L/abstract) |
| 26 | CoRoT-7 b | 21,424 | 1.68135 | +0.11209 / −0.11209 | スーパーアース | [Stassun et al. 2017](https://ui.adsabs.harvard.edu/abs/2017AJ....153..136S/abstract) |
| 27 | AU Mic b | 61,034 | 4.79 | +0.29 / −0.29 | 海王星型 | [Mallorquín et al. 2024](https://ui.adsabs.harvard.edu/abs/2024A&A...689A.132M/abstract) |
| 28 | WASP-12 b | 280,651 | 22.02564708 | +0.9863903 / −0.97518132 | ガス巨星型 | [Leonardi et al. 2024](https://ui.adsabs.harvard.edu/abs/2024A&A...686A..84L/abstract) |
| 29 | TRAPPIST-1 c | 13,978 | 1.097 | +0.014 / −0.012 | 地球型 | [Agol et al. 2021](https://ui.adsabs.harvard.edu/abs/2021PSJ.....2....1A/abstract) |
| 30 | Kepler-93 b | 18,833 | 1.478 | +0.019 / −0.019 | スーパーアース | [Bonomo et al. 2023](https://ui.adsabs.harvard.edu/abs/2023A&A...677A..33B/abstract) |
| 31 | pi Men c | 26,851 | 2.10728837 | +0.04483592 / −0.04483592 | 海王星型 | [Larsen et al. 2026](https://ui.adsabs.harvard.edu/abs/2026AJ....172..159L/abstract) |
| 32 | WASP-96 b | 171,380 | 13.45 | +0.67 / −0.67 | ガス巨星型 | [Hellier et al. 2014](https://ui.adsabs.harvard.edu/abs/2014MNRAS.440.1982H/abstract) |
| 33 | Kepler-20 e | 10,461 | 0.821 | +0.022 / −0.022 | 地球型 | [Bonomo et al. 2023](https://ui.adsabs.harvard.edu/abs/2023A&A...677A..33B/abstract) |
| 34 | Kepler-62 e | 20,515 | 1.61 | +0.05 / −0.05 | スーパーアース | [Borucki et al. 2013](https://ui.adsabs.harvard.edu/abs/2013Sci...340..587B/abstract) |
| 35 | TOI-178 d | 34,340 | 2.695 | +0.041 / −0.046 | 海王星型 | [Leleu et al. 2024](https://ui.adsabs.harvard.edu/abs/2024A&A...688A.211L/abstract) |
| 36 | WASP-76 b | 264,797 | 20.78145022 | +0.86309151 / −0.85188253 | ガス巨星型 | [Ehrenreich et al. 2020](https://ui.adsabs.harvard.edu/abs/2020Natur.580..597E/abstract) |
| 37 | LHS 475 b | 12,627 | 0.991 | +0.05 / −0.05 | 地球型 | [Lustig-Yaeger et al. 2023](https://ui.adsabs.harvard.edu/abs/2023NatAs...7.1317L/abstract) |
| 38 | LHS 3844 b | 16,386 | 1.286 | +0.043 / −0.044 | スーパーアース | [Nagel et al. 2026](https://ui.adsabs.harvard.edu/abs/2026A&A...710A.311N/abstract) |
| 39 | HD 110067 b | 28,032 | 2.2 | +0.03 / −0.03 | 海王星型 | [Luque et al. 2023](https://ui.adsabs.harvard.edu/abs/2023Natur.623..932L/abstract) |
| 40 | Kepler-7 b | 231,662 | 18.180998 | +0.145717 / −0.145717 | ガス巨星型 | [Esteves et al. 2015](https://ui.adsabs.harvard.edu/abs/2015ApJ...804..150E/abstract) |
| 41 | Kepler-444 b | 5,135 | 0.403 | +0.016 / −0.014 | 地球型 | [Campante et al. 2015](https://ui.adsabs.harvard.edu/abs/2015ApJ...799..170C/abstract) |
| 42 | HD 219134 b | 19,801 | 1.554 | +0.056 / −0.056 | スーパーアース | [Bétrisey et al. 2026](https://ui.adsabs.harvard.edu/abs/2026arXiv261013200B/abstract) |
| 43 | Kepler-47 c | 59,250 | 4.65 | +0.09 / −0.07 | 海王星型 | [Orosz et al. 2019](https://ui.adsabs.harvard.edu/abs/2019AJ....157..174O/abstract) |
| 44 | HAT-P-67 b | 305,645 | 23.9872187 | +0.28022452 / −0.28022452 | ガス巨星型 | [Wang et al. 2025](https://ui.adsabs.harvard.edu/abs/2025AJ....169..336W/abstract) |
| 45 | SPECULOOS-3 b | 12,449 | 0.977 | +0.022 / −0.022 | 地球型 | [Gillon et al. 2024](https://ui.adsabs.harvard.edu/abs/2024NatAs...8..865G/abstract) |
| 46 | Kepler-20 b | 22,592 | 1.773 | +0.053 / −0.03 | スーパーアース | [Bonomo et al. 2023](https://ui.adsabs.harvard.edu/abs/2023A&A...677A..33B/abstract) |
| 47 | Kepler-11 e | 53,389 | 4.19 | +0.07 / −0.09 | 海王星型 | [Lissauer et al. 2013](https://ui.adsabs.harvard.edu/abs/2013ApJ...770..131L/abstract) |
| 48 | TrES-2 b | 194,242 | 15.24424 | +0.89672 / −0.89672 | ガス巨星型 | [Stassun et al. 2017](https://ui.adsabs.harvard.edu/abs/2017AJ....153..136S/abstract) |
| 49 | L 98-59 b | 10,665 | 0.837 | +0.019 / −0.019 | 地球型 | [Cadieux et al. 2025](https://ui.adsabs.harvard.edu/abs/2025AJ....170..154C/abstract) |
| 50 | L 98-59 c | 16,934 | 1.329 | +0.029 / −0.029 | スーパーアース | [Cadieux et al. 2025](https://ui.adsabs.harvard.edu/abs/2025AJ....170..154C/abstract) |
| 51 | TOI-270 c | 29,689 | 2.33 | +0.01 / −0.01 | 海王星型 | [Kaye et al. 2022](https://ui.adsabs.harvard.edu/abs/2022MNRAS.510.5464K/abstract) |
| 52 | Kepler-34 b | 109,122 | 8.564 | +0.135 / −0.157 | ガス巨星型 | [Welsh et al. 2012](https://ui.adsabs.harvard.edu/abs/2012Natur.481..475W/abstract) |

## アークトゥルス の区間（54個）

| 番号 | 惑星名 | 直径の目安（km） | 半径比 | 誤差（＋ / −） | 区分 | 文献 |
| ---: | --- | ---: | ---: | ---: | --- | --- |
| 53 | TRAPPIST-1 d | 10,041 | 0.788 | +0.011 / −0.01 | 地球型 | [Agol et al. 2021](https://ui.adsabs.harvard.edu/abs/2021PSJ.....2....1A/abstract) |
| 54 | LHS 1140 c | 16,208 | 1.272 | +0.026 / −0.026 | スーパーアース | [Cadieux et al. 2024](https://ui.adsabs.harvard.edu/abs/2024ApJ...960L...3C/abstract) |
| 55 | Kepler-20 c | 36,875 | 2.894 | +0.036 / −0.033 | 海王星型 | [Bonomo et al. 2023](https://ui.adsabs.harvard.edu/abs/2023A&A...677A..33B/abstract) |
| 56 | HD 80606 b | 147,395 | 11.56766808 | +0.16813471 / −0.16813471 | ガス巨星型 | [Pearson et al. 2022](https://ui.adsabs.harvard.edu/abs/2022AJ....164..178P/abstract) |
| 57 | TOI-700 e | 11,710 | 0.919 | +0.028 / −0.024 | 地球型 | [Pass et al. 2026](https://ui.adsabs.harvard.edu/abs/2026AJ....172..175P/abstract) |
| 58 | Kepler-138 d | 19,240 | 1.51 | +0.04 / −0.04 | スーパーアース | [Piaulet et al. 2023](https://ui.adsabs.harvard.edu/abs/2023NatAs...7..206P/abstract) |
| 59 | Kepler-37 d | 25,866 | 2.03 | +0.03 / −0.039 | 海王星型 | [Bonomo et al. 2023](https://ui.adsabs.harvard.edu/abs/2023A&A...677A..33B/abstract) |
| 60 | WASP-107 b | 133,541 | 10.48039695 | +0.25780656 / −0.25780656 | ガス巨星型 | [Yee & Vissapragada 2026](https://ui.adsabs.harvard.edu/abs/2026ApJ..1000L..54Y/abstract) |
| 61 | Kepler-1649 c | 13,507 | 1.06 | +0.15 / −0.1 | 地球型 | [Vanderburg et al. 2020](https://ui.adsabs.harvard.edu/abs/2020ApJ...893L..27V/abstract) |
| 62 | TOI-561 b | 17,801 | 1.397 | +0.027 / −0.027 | スーパーアース | [Piotto et al. 2024](https://ui.adsabs.harvard.edu/abs/2024MNRAS.535.2763P/abstract) |
| 63 | TOI-178 e | 29,319 | 2.301 | +0.038 / −0.039 | 海王星型 | [Leleu et al. 2024](https://ui.adsabs.harvard.edu/abs/2024A&A...688A.211L/abstract) |
| 64 | WASP-43 b | 132,823 | 10.424 | +0.785 / −1.009 | ガス巨星型 | [Hellier et al. 2011](https://ui.adsabs.harvard.edu/abs/2011arXiv1104.2823H/abstract) |
| 65 | GJ 1132 b | 15,182 | 1.19151465 | +0.03811053 / −0.04483592 | 地球型 | [Xue et al. 2024](https://ui.adsabs.harvard.edu/abs/2024ApJ...973L...8X/abstract) |
| 66 | Kepler-11 b | 22,936 | 1.8 | +0.03 / −0.05 | スーパーアース | [Lissauer et al. 2013](https://ui.adsabs.harvard.edu/abs/2013ApJ...770..131L/abstract) |
| 67 | HD 110067 c | 30,428 | 2.388 | +0.036 / −0.036 | 海王星型 | [Luque et al. 2023](https://ui.adsabs.harvard.edu/abs/2023Natur.623..932L/abstract) |
| 68 | Kepler-35 b | 103,975 | 8.16 | +0.157 / −0.157 | ガス巨星型 | [Welsh et al. 2012](https://ui.adsabs.harvard.edu/abs/2012Natur.481..475W/abstract) |
| 69 | Kepler-68 c | 12,474 | 0.979 | +0.019 / −0.019 | 地球型 | [Bonomo et al. 2023](https://ui.adsabs.harvard.edu/abs/2023A&A...677A..33B/abstract) |
| 70 | Kepler-21 b | 20,884 | 1.639 | +0.019 / −0.015 | スーパーアース | [Bonomo et al. 2023](https://ui.adsabs.harvard.edu/abs/2023A&A...677A..33B/abstract) |
| 71 | Kepler-68 b | 30,033 | 2.357 | +0.023 / −0.023 | 海王星型 | [Bonomo et al. 2023](https://ui.adsabs.harvard.edu/abs/2023A&A...677A..33B/abstract) |
| 72 | Kepler-51 d | 123,597 | 9.7 | +0.5 / −0.5 | ガス巨星型 | [Masuda 2014](https://ui.adsabs.harvard.edu/abs/2014ApJ...783...53M/abstract) |
| 73 | TRAPPIST-1 f | 13,315 | 1.045 | +0.013 / −0.012 | 地球型 | [Agol et al. 2021](https://ui.adsabs.harvard.edu/abs/2021PSJ.....2....1A/abstract) |
| 74 | TOI-178 c | 22,349 | 1.754 | +0.032 / −0.04 | スーパーアース | [Leleu et al. 2024](https://ui.adsabs.harvard.edu/abs/2024A&A...688A.211L/abstract) |
| 75 | HIP 41378 b | 33,639 | 2.64 | +0.022 / −0.024 | 海王星型 | [Grouffal et al. 2026](https://ui.adsabs.harvard.edu/abs/2026arXiv260623103G/abstract) |
| 76 | WASP-17 b | 267,083 | 20.96083 | +2.69016 / −2.69016 | ガス巨星型 | [Stassun et al. 2017](https://ui.adsabs.harvard.edu/abs/2017AJ....153..136S/abstract) |
| 77 | LP 791-18 d | 13,150 | 1.032 | +0.044 / −0.043 | 地球型 | [Greklek-McKeon et al. 2025](https://ui.adsabs.harvard.edu/abs/2025AJ....170...65G/abstract) |
| 78 | L 98-59 d | 20,731 | 1.627 | +0.041 / −0.041 | スーパーアース | [Cadieux et al. 2025](https://ui.adsabs.harvard.edu/abs/2025AJ....170..154C/abstract) |
| 79 | Kepler-25 c | 66,475 | 5.217 | +0.07 / −0.065 | 海王星型 | [Mills et al. 2019](https://ui.adsabs.harvard.edu/abs/2019AJ....157..145M/abstract) |
| 80 | WASP-47 b | 163,862 | 12.86 | +0.1 / −0.1 | ガス巨星型 | [Nascimbeni et al. 2023](https://ui.adsabs.harvard.edu/abs/2023A&A...673A..42N/abstract) |
| 81 | Kepler-138 b | 8,155 | 0.64 | +0.02 / −0.02 | 地球型 | [Piaulet et al. 2023](https://ui.adsabs.harvard.edu/abs/2023NatAs...7..206P/abstract) |
| 82 | Kepler-107 b | 19,572 | 1.536 | +0.025 / −0.025 | スーパーアース | [Bonomo et al. 2023](https://ui.adsabs.harvard.edu/abs/2023A&A...677A..33B/abstract) |
| 83 | Kepler-107 e | 36,990 | 2.903 | +0.035 / −0.035 | 海王星型 | [Bonomo et al. 2023](https://ui.adsabs.harvard.edu/abs/2023A&A...677A..33B/abstract) |
| 84 | HAT-P-7 b | 215,666 | 16.92559 | +2.35389 / −2.35389 | ガス巨星型 | [Stassun et al. 2017](https://ui.adsabs.harvard.edu/abs/2017AJ....153..136S/abstract) |
| 85 | GJ 238 b | 7,212 | 0.566 | +0.014 / −0.014 | 地球型 | [Tey et al. 2024](https://ui.adsabs.harvard.edu/abs/2024AJ....167..283T/abstract) |
| 86 | WASP-47 e | 23,318 | 1.83 | +0.02 / −0.02 | スーパーアース | [Nascimbeni et al. 2023](https://ui.adsabs.harvard.edu/abs/2023A&A...673A..42N/abstract) |
| 87 | HD 110067 d | 36,340 | 2.852 | +0.039 / −0.039 | 海王星型 | [Luque et al. 2023](https://ui.adsabs.harvard.edu/abs/2023Natur.623..932L/abstract) |
| 88 | HD 149026 b | 105,691 | 8.29466 | +0.22418 / −0.22418 | ガス巨星型 | [Stassun et al. 2017](https://ui.adsabs.harvard.edu/abs/2017AJ....153..136S/abstract) |
| 89 | Kepler-444 c | 6,333 | 0.497 | +0.021 / −0.017 | 地球型 | [Campante et al. 2015](https://ui.adsabs.harvard.edu/abs/2015ApJ...799..170C/abstract) |
| 90 | HD 219134 c | 18,667 | 1.465 | +0.048 / −0.048 | スーパーアース | [Bétrisey et al. 2026](https://ui.adsabs.harvard.edu/abs/2026arXiv261013200B/abstract) |
| 91 | Kepler-11 c | 36,570 | 2.87 | +0.05 / −0.06 | 海王星型 | [Lissauer et al. 2013](https://ui.adsabs.harvard.edu/abs/2013ApJ...770..131L/abstract) |
| 92 | Kepler-1647 b | 151,297 | 11.8739 | +0.1377 / −0.1377 | ガス巨星型 | [Kostov et al. 2016](https://ui.adsabs.harvard.edu/abs/2016ApJ...827...86K/abstract) |
| 93 | K2-229 b | 12,742 | 1 | +0.02 / −0.02 | 地球型 | [Adams et al. 2021](https://ui.adsabs.harvard.edu/abs/2021PSJ.....2..152A/abstract) |
| 94 | K2-141 b | 19,240 | 1.51 | +0.05 / −0.05 | スーパーアース | [Bonomo et al. 2023](https://ui.adsabs.harvard.edu/abs/2023A&A...677A..33B/abstract) |
| 95 | TOI-178 f | 30,797 | 2.417 | +0.041 / −0.048 | 海王星型 | [Leleu et al. 2024](https://ui.adsabs.harvard.edu/abs/2024A&A...688A.211L/abstract) |
| 96 | TOI-1338 b | 97,616 | 7.661 | +0.053 / −0.053 | ガス巨星型 | [Wang & Liu 2024](https://ui.adsabs.harvard.edu/abs/2024AJ....168...31W/abstract) |
| 97 | Kepler-102 f | 10,971 | 0.861 | +0.022 / −0.022 | 地球型 | [Bonomo et al. 2023](https://ui.adsabs.harvard.edu/abs/2023A&A...677A..33B/abstract) |
| 98 | TOI-270 b | 16,310 | 1.28 | +0.05 / −0.04 | スーパーアース | [Kaye et al. 2022](https://ui.adsabs.harvard.edu/abs/2022MNRAS.510.5464K/abstract) |
| 99 | Kepler-47 b | 38,863 | 3.05 | +0.04 / −0.04 | 海王星型 | [Orosz et al. 2019](https://ui.adsabs.harvard.edu/abs/2019AJ....157..174O/abstract) |
| 100 | WASP-189 b | 231,233 | 18.14733975 | +0.23538859 / −0.23538859 | ガス巨星型 | [Lendl et al. 2020](https://ui.adsabs.harvard.edu/abs/2020A&A...643A..94L/abstract) |
| 101 | TOI-178 b | 15,290 | 1.2 | +0.041 / −0.037 | 地球型 | [Leleu et al. 2024](https://ui.adsabs.harvard.edu/abs/2024A&A...688A.211L/abstract) |
| 102 | HD 110067 e | 24,719 | 1.94 | +0.04 / −0.04 | スーパーアース | [Luque et al. 2023](https://ui.adsabs.harvard.edu/abs/2023Natur.623..932L/abstract) |
| 103 | HD 110067 f | 33,142 | 2.601 | +0.042 / −0.042 | 海王星型 | [Luque et al. 2023](https://ui.adsabs.harvard.edu/abs/2023Natur.623..932L/abstract) |
| 104 | WASP-69 b | 142,838 | 11.21 | +0.22 / −0.22 | ガス巨星型 | [Allart et al. 2025](https://ui.adsabs.harvard.edu/abs/2025A&A...700A...7A/abstract) |
| 105 | TOI-700 b | 12,271 | 0.963 | +0.037 / −0.034 | 地球型 | [Pass et al. 2026](https://ui.adsabs.harvard.edu/abs/2026AJ....172..175P/abstract) |
| 106 | HD 260655 c | 19,533 | 1.533 | +0.051 / −0.046 | スーパーアース | [Luque et al. 2022](https://ui.adsabs.harvard.edu/abs/2022A&A...664A.199L/abstract) |

## ベテルギウス の区間（54個）

| 番号 | 惑星名 | 直径の目安（km） | 半径比 | 誤差（＋ / −） | 区分 | 文献 |
| ---: | --- | ---: | ---: | ---: | --- | --- |
| 107 | K2-24 b | 71,839 | 5.638 | +0.065 / −0.061 | 海王星型 | [Nascimbeni et al. 2024](https://ui.adsabs.harvard.edu/abs/2024A&A...690A.349N/abstract) |
| 108 | Kepler-453 b | 79,051 | 6.204 | +0.039 / −0.039 | ガス巨星型 | [Welsh et al. 2015](https://ui.adsabs.harvard.edu/abs/2015ApJ...809...26W/abstract) |
| 109 | TRAPPIST-1 g | 14,386 | 1.129 | +0.015 / −0.013 | 地球型 | [Agol et al. 2021](https://ui.adsabs.harvard.edu/abs/2021PSJ.....2....1A/abstract) |
| 110 | Kepler-36 b | 19,088 | 1.498 | +0.061 / −0.049 | スーパーアース | [Vissapragada et al. 2020](https://ui.adsabs.harvard.edu/abs/2020AJ....159..108V/abstract) |
| 111 | WASP-47 d | 46,508 | 3.65 | +0.03 / −0.03 | 海王星型 | [Nascimbeni et al. 2023](https://ui.adsabs.harvard.edu/abs/2023A&A...673A..42N/abstract) |
| 112 | HIP 41378 f | 120,667 | 9.47 | +0.07 / −0.07 | ガス巨星型 | [Grouffal et al. 2026](https://ui.adsabs.harvard.edu/abs/2026arXiv260623103G/abstract) |
| 113 | Kepler-444 d | 6,753 | 0.53 | +0.022 / −0.019 | 地球型 | [Campante et al. 2015](https://ui.adsabs.harvard.edu/abs/2015ApJ...799..170C/abstract) |
| 114 | LP 890-9 c | 17,418 | 1.367 | +0.055 / −0.039 | スーパーアース | [Delrez et al. 2022](https://ui.adsabs.harvard.edu/abs/2022A&A...667A..59D/abstract) |
| 115 | TOI-178 g | 37,449 | 2.939 | +0.057 / −0.055 | 海王星型 | [Leleu et al. 2024](https://ui.adsabs.harvard.edu/abs/2024A&A...688A.211L/abstract) |
| 116 | WASP-4 b | 192,671 | 15.12091496 | +0.12329879 / −0.13450777 | ガス巨星型 | [Baştürk et al. 2025](https://ui.adsabs.harvard.edu/abs/2025MNRAS.541..714B/abstract) |
| 117 | K2-233 c | 15,112 | 1.186 | +0.026 / −0.026 | 地球型 | [Fardella et al. 2026](https://ui.adsabs.harvard.edu/abs/2026arXiv261009954F/abstract) |
| 118 | Kepler-138 c | 19,240 | 1.51 | +0.04 / −0.04 | スーパーアース | [Piaulet et al. 2023](https://ui.adsabs.harvard.edu/abs/2023NatAs...7..206P/abstract) |
| 119 | HD 110067 g | 33,218 | 2.607 | +0.052 / −0.052 | 海王星型 | [Luque et al. 2023](https://ui.adsabs.harvard.edu/abs/2023Natur.623..932L/abstract) |
| 120 | K2-24 c | 101,044 | 7.93 | +0.12 / −0.13 | ガス巨星型 | [Nascimbeni et al. 2024](https://ui.adsabs.harvard.edu/abs/2024A&A...690A.349N/abstract) |
| 121 | Kepler-197 b | 12,997 | 1.02 | +0.04 / −0.04 | 地球型 | [Rowe et al. 2014](https://ui.adsabs.harvard.edu/abs/2014ApJ...784...45R/abstract) |
| 122 | Kepler-107 c | 20,349 | 1.597 | +0.026 / −0.026 | スーパーアース | [Bonomo et al. 2023](https://ui.adsabs.harvard.edu/abs/2023A&A...677A..33B/abstract) |
| 123 | TOI-561 c | 36,506 | 2.865 | +0.041 / −0.041 | 海王星型 | [Piotto et al. 2024](https://ui.adsabs.harvard.edu/abs/2024MNRAS.535.2763P/abstract) |
| 124 | CoRoT-1 b | 212,791 | 16.7 | +0.9 / −0.9 | ガス巨星型 | [Barge et al. 2008](https://ui.adsabs.harvard.edu/abs/2008A&A...482L..17B/abstract) |
| 125 | GJ 3929 b | 13,889 | 1.09 | +0.04 / −0.04 | 地球型 | [Beard et al. 2022](https://ui.adsabs.harvard.edu/abs/2022ApJ...936...55B/abstract) |
| 126 | TOI-431 b | 16,310 | 1.28 | +0.04 / −0.04 | スーパーアース | [Osborn et al. 2021](https://ui.adsabs.harvard.edu/abs/2021MNRAS.507.2782O/abstract) |
| 127 | Kepler-20 d | 33,206 | 2.606 | +0.053 / −0.039 | 海王星型 | [Bonomo et al. 2023](https://ui.adsabs.harvard.edu/abs/2023A&A...677A..33B/abstract) |
| 128 | TOI-199 b | 115,688 | 9.07927437 | +0.0560449 / −0.0560449 | ガス巨星型 | [Hobson et al. 2023](https://ui.adsabs.harvard.edu/abs/2023AJ....166..201H/abstract) |
| 129 | GJ 1252 b | 15,163 | 1.19 | +0.05 / −0.05 | 地球型 | [Weisserman et al. 2026](https://ui.adsabs.harvard.edu/abs/2026A&A...709A.165W/abstract) |
| 130 | HD 3167 b | 20,400 | 1.601 | +0.048 / −0.036 | スーパーアース | [Coy et al. 2026](https://ui.adsabs.harvard.edu/abs/2026ApJ..1005L..77C/abstract) |
| 131 | Kepler-11 d | 39,755 | 3.12 | +0.06 / −0.07 | 海王星型 | [Lissauer et al. 2013](https://ui.adsabs.harvard.edu/abs/2013ApJ...770..131L/abstract) |
| 132 | HAT-P-1 b | 188,386 | 14.784671 | +0.212971 / −0.212971 | ガス巨星型 | [Nikolov et al. 2014](https://ui.adsabs.harvard.edu/abs/2014MNRAS.437...46N/abstract) |
| 133 | TRAPPIST-1 h | 9,620 | 0.755 | +0.014 / −0.014 | 地球型 | [Agol et al. 2021](https://ui.adsabs.harvard.edu/abs/2021PSJ.....2....1A/abstract) |
| 134 | Kepler-62 b | 16,692 | 1.31 | +0.04 / −0.04 | スーパーアース | [Borucki et al. 2013](https://ui.adsabs.harvard.edu/abs/2013Sci...340..587B/abstract) |
| 135 | HIP 41378 d | 46,508 | 3.65 | +0.029 / −0.029 | 海王星型 | [Grouffal et al. 2026](https://ui.adsabs.harvard.edu/abs/2026arXiv260623103G/abstract) |
| 136 | Kepler-17 b | 187,053 | 14.68 | +0.22 / −0.22 | ガス巨星型 | [Désert et al. 2011](https://ui.adsabs.harvard.edu/abs/2011ApJS..197...14D/abstract) |
| 137 | LHS 1478 b | 14,959 | 1.174 | +0.055 / −0.055 | 地球型 | [August et al. 2025](https://ui.adsabs.harvard.edu/abs/2025A&A...695A.171A/abstract) |
| 138 | LP 890-9 b | 16,819 | 1.32 | +0.053 / −0.027 | スーパーアース | [Delrez et al. 2022](https://ui.adsabs.harvard.edu/abs/2022A&A...667A..59D/abstract) |
| 139 | Kepler-25 b | 35,015 | 2.748 | +0.038 / −0.035 | 海王星型 | [Mills et al. 2019](https://ui.adsabs.harvard.edu/abs/2019AJ....157..145M/abstract) |
| 140 | WASP-10 b | 154,255 | 12.106 | +0.224 / −0.224 | ガス巨星型 | [Johnson et al. 2009](https://ui.adsabs.harvard.edu/abs/2009ApJ...692L.100J/abstract) |
| 141 | Kepler-444 e | 6,957 | 0.546 | +0.017 / −0.015 | 地球型 | [Campante et al. 2015](https://ui.adsabs.harvard.edu/abs/2015ApJ...799..170C/abstract) |
| 142 | HD 136352 b | 21,203 | 1.664 | +0.043 / −0.043 | スーパーアース | [Delrez et al. 2021](https://ui.adsabs.harvard.edu/abs/2021NatAs...5..775D/abstract) |
| 143 | TOI-421 c | 64,857 | 5.09 | +0.07 / −0.07 | 海王星型 | [Krenn et al. 2024](https://ui.adsabs.harvard.edu/abs/2024A&A...686A.301K/abstract) |
| 144 | WASP-6 b | 159,821 | 12.5428494 | +0.19055267 / −0.20176165 | ガス巨星型 | [McGruder et al. 2023](https://ui.adsabs.harvard.edu/abs/2023ApJ...944L..56M/abstract) |
| 145 | HD 63433 d | 13,672 | 1.073 | +0.046 / −0.044 | 地球型 | [Capistrant et al. 2024](https://ui.adsabs.harvard.edu/abs/2024AJ....167...54C/abstract) |
| 146 | Kepler-406 b | 18,221 | 1.43 | +0.03 / −0.03 | スーパーアース | [Marcy et al. 2014](https://ui.adsabs.harvard.edu/abs/2014ApJS..210...20M/abstract) |
| 147 | HIP 41378 e | 66,131 | 5.19 | +0.04 / −0.04 | 海王星型 | [Grouffal et al. 2026](https://ui.adsabs.harvard.edu/abs/2026arXiv260623103G/abstract) |
| 148 | K2-99 b | 151,394 | 11.88151954 | +0.11208981 / −0.11208981 | ガス巨星型 | [Smith et al. 2022](https://ui.adsabs.harvard.edu/abs/2022MNRAS.510.5035S/abstract) |
| 149 | Kepler-1649 b | 12,959 | 1.017 | +0.051 / −0.051 | 地球型 | [Vanderburg et al. 2020](https://ui.adsabs.harvard.edu/abs/2020ApJ...893L..27V/abstract) |
| 150 | K2-3 d | 18,578 | 1.458 | +0.056 / −0.051 | スーパーアース | [Diamond-Lowe et al. 2022](https://ui.adsabs.harvard.edu/abs/2022AJ....164..172D/abstract) |
| 151 | HD 95338 b | 54,431 | 4.27174254 | +0.03923143 / −0.03923143 | 海王星型 | [Kálmán et al. 2025](https://ui.adsabs.harvard.edu/abs/2025A&A...701A.240K/abstract) |
| 152 | WASP-25 b | 175,960 | 13.80946422 | +0.15692573 / −0.19055267 | ガス巨星型 | [McGruder et al. 2023](https://ui.adsabs.harvard.edu/abs/2023ApJ...944L..56M/abstract) |
| 153 | GJ 357 b | 15,290 | 1.2 | +0.06 / −0.06 | 地球型 | [Oddo et al. 2023](https://ui.adsabs.harvard.edu/abs/2023AJ....165..134O/abstract) |
| 154 | GJ 806 b | 16,960 | 1.331 | +0.023 / −0.023 | スーパーアース | [Palle et al. 2023](https://ui.adsabs.harvard.edu/abs/2023A&A...678A..80P/abstract) |
| 155 | TOI-1853 b | 44,087 | 3.46 | +0.08 / −0.08 | 海王星型 | [Naponiello et al. 2023](https://ui.adsabs.harvard.edu/abs/2023Natur.622..255N/abstract) |
| 156 | K2-287 b | 120,973 | 9.494023 | +0.145717 / −0.145717 | ガス巨星型 | [Jordán et al. 2019](https://ui.adsabs.harvard.edu/abs/2019AJ....157..100J/abstract) |
| 157 | HD 21749 c | 12,538 | 0.984 | +0.038 / −0.038 | 地球型 | [Hobson et al. 2026](https://ui.adsabs.harvard.edu/abs/2026A&A...711A.198H/abstract) |
| 158 | HD 108236 b | 20,578 | 1.615 | +0.051 / −0.051 | スーパーアース | [Bonfanti et al. 2021](https://ui.adsabs.harvard.edu/abs/2021A&A...646A.157B/abstract) |
| 159 | Kepler-595 b | 47,247 | 3.708 | +0.01 / −0.01 | 海王星型 | [Yoffe et al. 2021](https://ui.adsabs.harvard.edu/abs/2021ApJ...908..114Y/abstract) |
| 160 | TrES-5 b | 170,533 | 13.383546 | +0.168135 / −0.168135 | ガス巨星型 | [Mislis et al. 2015](https://ui.adsabs.harvard.edu/abs/2015MNRAS.448.2617M/abstract) |
