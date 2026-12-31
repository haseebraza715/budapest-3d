const assetsURL={
  "cityStreamSize": 219729392,
  "city": [
    "stream/city-eaea404f6504331d.bin",
    "stream/city-a1855450e996d010.bin",
    "stream/city-ea28513929654345.bin",
    "stream/city-5e6e6a4ba6ada2d8.bin",
    "stream/city-2a9a82544efb38c3.bin",
    "stream/city-3319daeb38c99e65.bin",
    "stream/city-4dc1d2bf1fa30578.bin",
    "stream/city-d77355455b4008bb.bin",
    "stream/city-b79b5f57d724c80f.bin",
    "stream/city-a599b94477a40258.bin",
    "stream/city-1571424a646e3059.bin",
    "stream/city-bf8210a0a526767b.bin",
    "stream/city-b1963be1f6706bb5.bin",
    "stream/city-048b8d9581c01110.bin"
  ],
  "compactVertices": 9319285,
  "compact": [
    "stream/compact-96f719ecc64f1f17.bin",
    "stream/compact-e2bfbeb62e1dbab9.bin",
    "stream/compact-c2a3221270c31b72.bin",
    "stream/compact-e296ab5e931447e3.bin"
  ],
  "atlas": "stream/atlas-a5be145148823176.bin",
  "meta": "stream/meta-8bb435aa2da35bed.bin",
  "leaves": "stream/leaves-ff9acb54ce13d910.bin",
  "day": "stream/day-c143aba85d4109c8.bin",
  "roads": "stream/roads-c920705e591a9fec.bin",
  "folk": "stream/folk-006f79b06572021f.bin",
  "river": "stream/river-b02b0c7d8407c74c.mp3",
  "map0": "stream/map0-a310f3ab0279362f.jpg",
  "map1": "stream/map1-4613ae88948af257.jpg",
  "map2": "stream/map2-938d3f87755ab3c4.jpg",
  "map3": "stream/map3-456eb490d0eb4a56.jpg",
  "map4": "stream/map4-5357b7b39d5ec0a0.jpg",
  "map5": "stream/map5-aa64c665ea44b08a.jpg",
  "map6": "stream/map6-1882169d90f4ca1d.jpg",
  "map7": "stream/map7-30650a7f1cd4829f.jpg",
  "map8": "stream/map8-0ccc1a54bd125cc9.jpg",
  "map9": "stream/map9-b5e17b45c6f8f942.jpg",
  "map10": "stream/map10-4a64ded102e099c9.jpg",
  "map11": "stream/map11-ca84b1f7777efaaf.jpg",
  "map12": "stream/map12-475b096786639940.jpg",
  "map13": "stream/map13-818d9958caf59827.jpg",
  "map14": "stream/map14-373aef5c022d4e1d.jpg",
  "map15": "stream/map15-2828d0b0f7b9ef08.jpg",
  "map16": "stream/map16-a270d67ec0a67f65.jpg",
  "map17": "stream/map17-b71934de808cf37a.jpg",
  "map18": "stream/map18-e0bd90bd79a467ff.jpg",
  "map19": "stream/map19-a1975b91d5adf735.jpg",
  "map20": "stream/map20-a96a316ce5fef7fd.jpg",
  "map21": "stream/map21-81f362445a130c29.jpg",
  "map22": "stream/map22-a2ecf3e6a35a7e32.jpg",
  "map23": "stream/map23-b7b78999d6cc56bd.jpg",
  "dusk": "stream/dusk-21ba69a13dfd0954.jpg",
  "signs": "stream/signs-b46e09446f3140eb.bin"
};

const compactCity = new URLSearchParams(location.search).get('mesh') !== 'full'

const lightThumbs = [
  'views/place-a9156e1499efd3.jpg',
  'views/place-ef78ee6606386b.jpg',
  'views/place-cd6f1b4762e99a.jpg',
  'views/place-01388c1d5d63bb.jpg',
  'views/place-80adec0a63154a.jpg',
  'views/place-84412a1867e349.jpg',
  'views/place-ab52a71530b4ba.jpg',
  'views/place-d2a4777203367c.jpg',
  'views/place-601b5ec66f15ee.jpg',
]
const thumbs = [
  'views/place-2cbb792819a30a.jpg',
  'views/place-fd1cb4c5b17586.jpg',
  'views/place-8b350c6d7c18c6.jpg',
  'views/place-be67a69639873b.jpg',
  'views/place-273b43b5e0dd4e.jpg',
  'views/place-529e14ec2b3ca5.jpg',
  'views/place-a91fa686d465a9.jpg',
  'views/place-174c6815ce27bc.jpg',
  'views/place-4d1569a9d86212.jpg',
  'views/place-a95212e99bc2d8.jpg',
  'views/place-6337da2cd1348f.jpg',
  'views/place-8eef519a3e22f3.jpg',
  'views/place-2dc77b2f1135c3.jpg',
  'views/place-064a7e42a1a4ad.jpg',
  'views/place-5f49cc2cde9ad4.jpg',
  'views/place-84e406cdec46c6.jpg',
  'views/place-8dd322059d9cf0.jpg',
  'views/place-35655dd3c862f9.jpg',
  'views/place-36f255163a6bc3.jpg',
  'views/place-0de1fd804432c9.jpg',
  'views/place-04c4568ce5f880.jpg',
  'views/place-36b420a8997ca1.jpg',
  'views/place-ea7ac25b1c6052.jpg',
  'views/place-d728bd08281ce3.jpg',
  'views/place-2482592d2a722c.jpg',
  'views/place-da3537ba649a60.jpg',
  'views/place-36b5371c9639c7.jpg',
  'views/place-56364375c44258.jpg',
  'views/place-39bd94dc520b2d.jpg',
  'views/place-3c081ade426869.jpg',
  'views/place-794283de5e7092.jpg',
  'views/place-cbc85ca39b8eed.jpg',
  'views/place-058684834d430b.jpg',
  'views/place-b90bcbf71332f6.jpg',
  'views/place-850824a9681031.jpg',
  'views/place-a5738b3c28fea7.jpg',
  'views/place-352e14fc6b41e5.jpg',
  'views/place-92360abf2f5ef3.jpg',
  'views/place-2c0502165e81cb.jpg',
  'views/place-456960aba530df.jpg',
  'views/place-160a713a638bd9.jpg',
  'views/place-c93a4d0e4c0d20.jpg',
  'views/place-a2ae047f8ffed3.jpg',
  'views/place-0503e37f638141.jpg',
]
const cards = {
  'cue-23': 'views/place-e9c598d70fb8fc.jpg',
  'cue-38': 'views/place-08bbc1b9e92194.jpg',
  'cue-63': 'views/place-6bd840bcbeb2e0.jpg',
  'cue-78': 'views/place-23d8133d79eda8.jpg',
  'cue-88': 'views/place-ef819875a02460.jpg',
  'cue-93': 'views/place-94a214204cf596.jpg',
  'cue-98': 'views/place-51b1f47673eed2.jpg',
  'geo-buda': 'views/place-f53f53be1d4e65.jpg',
  'geo-campus': 'views/place-d1d8a76b0bafb1.jpg',
  'geo-castle': 'views/place-8ef8a54d7683dd.jpg',
  'geo-chain-side': 'views/place-248d050954b2c0.jpg',
  'geo-chain': 'views/place-f74d18c44dced1.jpg',
  'geo-clark': 'views/place-89a12b86cd9301.jpg',
  'geo-gellert': 'views/place-17472090712e68.jpg',
  'geo-hotel': 'views/place-1c221d6664bba0.jpg',
  'geo-kossuth': 'views/place-d3ad501c40f729.jpg',
  'geo-lagymanyos': 'views/place-39a769505efa33.jpg',
  'geo-lanchid': 'views/place-892d08b1320be5.jpg',
  'geo-parliament-night': 'views/place-b24a00b80428b2.jpg',
  'geo-parliament': 'views/place-458c244e294c5a.jpg',
  'geo-pest': 'views/place-5293b8ef132860.jpg',
  'geo-petofi-east': 'views/place-9717a1438d4d9b.jpg',
  'geo-petofi': 'views/place-f320b7e839d02a.jpg',
  'geo-skyline': 'views/place-a9bd949acef7a2.jpg',
  'geo-square': 'views/place-c8e9c59ddea84b.jpg',
  'geo-szabadsag': 'views/place-d68cbc7d19ee87.jpg',
}
const surveys = [
  {
    id: 'chain',
    scene: 15,
    hour: 10.1,
    fov: 68.2,
    eye: [-360.34, 64.4, 143.73],
    aim: [-108, -86.1, 69.52],
    time: 79.75,
    aspect: 0.664179104477612,
    name: 'Castle Hill funicular',
  },
  {
    id: 'chain-side',
    scene: 1,
    hour: 16.7,
    fov: 32.85,
    eye: [-167.9, 9, 11],
    aim: [-84, 15.7, 25.9],
    time: 2,
    aspect: 1.6795048143053646,
    name: 'Chain Bridge from Buda',
  },
  {
    id: 'gellert',
    scene: 19,
    hour: 10,
    fov: 26,
    eye: [799.687, 13, 1530.548],
    aim: [683.474, 26, 1683.259],
    time: 2,
    aspect: 1.5056179775280898,
    name: 'Hotel Gell\u00e9rt',
  },
  {
    id: 'skyline',
    scene: 3,
    hour: 17.69,
    fov: 13.65,
    eye: [34, 139, 1261],
    aim: [-1, 75, 20],
    time: 2,
    aspect: 1.5,
    name: 'The Danube from Gell\u00e9rt Hill',
  },
  {
    id: 'parliament',
    scene: 0,
    hour: 15.6,
    fov: 16.4,
    eye: [-251, 8.3, -948],
    aim: [160, 54.9, -904],
    time: 2,
    aspect: 2.913752913752914,
    name: 'Parliament from the river',
  },
  {
    id: 'parliament-night',
    scene: 0,
    hour: 20.6,
    fov: 15.9,
    eye: [-510.8, 69, -86.2],
    aim: [161, 90, -902],
    time: 2,
    aspect: 1.5,
    name: 'Parliament at night',
  },
  {
    id: 'castle',
    scene: 2,
    hour: 10.1,
    fov: 10.7,
    eye: [39, 138, 1271],
    aim: [-339, 84, 326],
    time: 2,
    aspect: 1.4817275747508305,
    name: 'Buda Castle from the south',
  },
  {
    id: 'petofi',
    scene: 17,
    hour: 13.8,
    fov: 32,
    eye: [1662, 4.35, 2207],
    aim: [1556, 4.65, 2226],
    time: 2,
    aspect: 1.3473684210526315,
    name: 'Pet\u0151fi Bridge',
  },
  {
    id: 'lanchid',
    scene: 1,
    hour: 12.6,
    fov: 35,
    eye: [0.0, 1529, 0.01],
    aim: [0.0, 9, 0.0],
    time: 3,
    aspect: 1.7777777777777777,
    name: 'Chain Bridge',
  },
  {
    id: 'kossuth',
    scene: 0,
    hour: 12.6,
    fov: 35,
    eye: [161.249, 1129, -901.66],
    aim: [161.249, 9, -901.67],
    time: 3,
    aspect: 1.7777777777777777,
    name: 'Parliament and Kossuth t\u00e9r',
  },
  {
    id: 'szabadsag',
    scene: 6,
    hour: 12.6,
    fov: 35,
    eye: [858.99, 1359, 1472.033],
    aim: [858.99, 9, 1472.023],
    time: 3,
    aspect: 1.7777777777777777,
    name: 'Liberty Bridge',
  },
  {
    id: 'lagymanyos',
    scene: 11,
    hour: 12.6,
    fov: 35,
    eye: [1311.843, 1859, 2741.7090000000003],
    aim: [1311.843, 9, 2741.699],
    time: 3,
    aspect: 1.7777777777777777,
    name: 'ELTE and the river',
  },
  {
    id: 'buda',
    scene: 2,
    hour: 14.4,
    fov: 42,
    eye: [-309, 607, 330.11],
    aim: [-309, 59, 330],
    time: 3,
    aspect: 1.6,
    name: 'Castle courtyards',
  },
  {
    id: 'pest',
    scene: 13,
    hour: 14.8,
    fov: 45,
    eye: [894, 297, 167],
    aim: [951, 20, 95],
    time: 3,
    aspect: 1.6,
    name: 'Pest rooftops',
  },
  {
    id: 'clark',
    scene: 1,
    hour: 13.4,
    fov: 45,
    eye: [-10, 185, 192],
    aim: [-204, 12, 64],
    time: 3,
    aspect: 1.6,
    name: 'Clark \u00c1d\u00e1m t\u00e9r',
  },
  {
    id: 'square',
    scene: 0,
    hour: 13.9,
    fov: 36,
    eye: [603, 407, -687],
    aim: [212, 11, -900],
    time: 3,
    aspect: 1.6,
    name: 'Kossuth Lajos t\u00e9r',
  },
  {
    id: 'campus',
    scene: 11,
    hour: 10.45,
    fov: 44,
    eye: [1675, 369, 2956],
    aim: [1407, 12, 2853],
    time: 3,
    aspect: 1.6,
    name: 'ELTE L\u00e1gym\u00e1nyos',
  },
  {
    id: 'hotel',
    scene: 19,
    hour: 10.4,
    fov: 41,
    eye: [891, 256, 1716],
    aim: [651, 16, 1667],
    time: 3,
    aspect: 1.6,
    name: 'Szent Gell\u00e9rt t\u00e9r',
  },
  {
    id: 'petofi-east',
    scene: 17,
    hour: 14.2,
    fov: 41,
    eye: [1430, 240, 1970],
    aim: [1673, 12, 2108],
    time: 6,
    aspect: 1.6,
    name: 'Bor\u00e1ros t\u00e9r',
  },
]

const clamp = (a, b, c) => Math.max(b, Math.min(c, a)),
  sqr = (x) => x * x,
  mix = (x, y, t) => x + (y - x) * t
const pi = Math.PI,
  rad = pi / 180,
  sin = Math.sin,
  cos = Math.cos,
  unit = (a) => {
    let k = 1 / (Math.hypot(...a) || 1)
    return a.map((x) => x * k)
  },
  dot = (a, b) => a[0] * b[0] + a[1] * b[1] + a[2] * b[2],
  cross = (a, b) => [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]]
const names = [
  'Parliament',
  'Chain Bridge',
  'Buda Castle',
  'Gellért Hill',
  'Danube panorama',
  'Pest embankment',
  'Liberty Bridge',
  'Fisherman’s Bastion',
  'Margaret Bridge',
  'Margaret Island',
  'BME · Műegyetem',
  'ELTE · Lágymányos',
  'A38 Hajó',
  'St Stephen’s Basilica',
  'Corvinus',
  'Castle Hill',
  'Citadella',
  'Petőfi Bridge',
  'Fővám Square',
  'Gellért Baths',
  'Parliament · Arcade',
  'Parliament · Dome',
  'Chain Bridge · Crest',
  'Chain Bridge · Chains',
  'BME · Main entrance',
  'ELTE · North block',
  'Matthias · Roof tiles',
  'Palace · Portico',
  'Jane Haining rakpart',
  'Lower Buda quay',
  'Szent Gellért tér',
  'Gellért Baths',
  'Citadella',
  'Liberty Statue',
  'Gellért Hill from Pest',
  'Várkert Bazár',
  'Elisabeth Bridge',
  'Danube promenade',
  'Castle Funicular',
  'North Building · ELTE',
  'Central Market Hall',
  'Corvinus University',
  'Pest streets',
  'Budapest · riverside',
]
const scenes = [
  [2, [-197.4845, 20.13, -891.6341], [128.5333, 41.29, -902.9409], 34.29],
  [3, [-135.8011, 26.765, 117.1682], [-54.8653, 20.0, 20.3723], 43.0],
  [4, [15.6083, 30.855, 114.3667], [-267.055, 62.31, 295.9184], 41.0],
  [9, [304.5719, 163.305, 1265.3816], [40.0, 28.0, 61.0], 36.0],
  [1, [541.06, 166.525, 814.16], [-27.0, 28.0, 16.0], 45.0],
  [8, [18.2805, 69.91, -1217.915], [47.3566, 23.54, -748.9104], 46.0],
  [10, [1028.1768, 33.455, 1514.4025], [788.8436, 18.77, 1478.6469], 44.0],
  [18, [-427.1613, 81.24, -427.7042], [-688.4313, 89.0, -340.7187], 33.0],
  [24, [59.9059, 17.075, -1674.0221], [32.1548, 11.075, -1732.4067], 42.0],
  [14, [106.135, 95.14, -1445.65], [34.0, 18.0, -1870.0], 46.0],
  [11, [1168.2793, 35.455, 1819.1742], [935.3033, 32.0, 1924.7356], 41.0],
  [12, [1736.3132, 71.605, 2698.1692], [1429.9916, 28.0, 2842.9141], 44.0],
  [19, [1533.1841, 18.075, 2499.2783], [1464.6195, 7.5, 2496.0151], 42.0],
  [26, [650.5593, 64.305, -173.7047], [778.1141, 47.0, -201.3493], 50.0],
  [27, [1007.9078, 31.38, 1572.6362], [1092.0, 24.0, 1443.0], 43.0],
  [7, [-228.16, 101.545, 136.855], [65.0, 20.0, -509.0], 50.0],
  [23, [601.524, 140.54, 1273.8645], [306.097, 124.0, 1350.9015], 32.0],
  [13, [1415.6954, 16.075, 2253.1697], [1464.0243, 11.075, 2264.2297], 44.0],
  [15, [1027.0554, 29.15, 1267.0634], [1120.0, 24.0, 1320.0], 44.0],
  [17, [838.1073, 28.92, 1709.7771], [682.9284, 27.0, 1669.7026], 42.0],
  [113, [66.049, 19.0, -960.987], [134.9682, 25.0, -974.4084], 25.0, 16.4],
  [114, [33.9846, 45.0, -908.2245], [153.1364, 73.0, -902.9457], 22.0, 17.35],
  [115, [-105.3346, 25.0, 38.0135], [-85.9711, 26.0, 29.3843], 22.0, 16.85],
  [111, [-116.1497, 25.4294, 93.6064], [-54.9152, 20.0, 20.3867], 26.0, 16.7],
  [108, [1035.5861, 20.0, 1864.7742], [941.6282, 28.0, 1919.837], 32.0, 9.2],
  [116, [1537.2389, 24.0, 2678.1475], [1386.6542, 28.0, 2726.0771], 26.0, 9.3],
  [117, [-482.4064, 107.0, -389.0791], [-687.5266, 103.0, -341.1447], 19.0, 9.22],
  [119, [-53.7634, 38.3905, 165.6747], [-266.507, 61.998, 296.5444], 22.0, 9.1],
  [135, [263.6497, 7.82, 162.0], [253.3317, 5.0, 115.0], 45.0, 15.7],
  [137, [-270.0438, 7.4, -535.0], [-268.8867, 6.0, -474.0], 47.0, 10.27],
  [134, [818.0, 95.0, 1656.0], [716.0, 9.0, 1591.0], 46.0, 9.8],
  [126, [797.0773, 33.0, 1715.6921], [687.7181, 27.0, 1676.1879], 32.0, 9.23],
  [128, [485.2908, 221.0, 1419.3308], [231.7545, 128.0, 1342.5239], 33.0, 9.4],
  [141, [452.7473, 154.0, 1370.0773], [341.0, 148.0, 1360.0], 19.0, 9.64],
  [127, [861.0, 79.0, 1280.0], [365.0, 78.0, 1337.0], 29.0, 9.26],
  [142, [97.0, 35.0, 491.0], [-70.0, 25.0, 453.0], 30.0, 9.4],
  [143, [742.0, 46.0, 1084.0], [422.0, 30.0, 896.0], 32.0, 15.75],
  [101, [232.4008, 6.17, 71.6322], [228.9916, 5.86, 71.2702], 37.0, 10.3],
  [104, [-280.955, 36.0, 135.1032], [-323.0, 37.0, 134.0], 33.0, 9.8],
  [125, [1470.0077, 29.0, 2724.9873], [1387.0398, 31.0, 2728.0396], 58.0, 10.2],
  [107, [1070.4938, 17.0, 1290.5869], [1123.624, 23.0, 1326.0718], 47.0, 16.2],
  [133, [1024.7152, 30.5633, 1553.7733], [1092.0, 24.0, 1443.0], 27.0, 16.35],
  [139, [929.0, 83.0, 345.0], [983.0, 9.0, 174.0], 42.0, 15.8],
  [144, [933.0, 237.0, 1746.0], [318.0, 40.0, 539.0], 39.0, 17.61],
]
const entry = [2, [-204, 22, -946], [175, 43, -900.5], 32.4]
scenes[0] = entry
scenes[4] = [1, [503, 125, 774], [-98, 40, 90], 39]
scenes[1] = [3, [-159, 25, 117], [-47, 21, 10], 40]
scenes[8] = [24, [83, 28, -1657], [8, 12, -1722], 38]
scenes[17] = [13, [1346, 33, 2206], [1465, 15, 2249], 40]
const modes = {
  clear: [0, 0.045, 0.01],
  mist: [0, 0.91, 0.28],
  drizzle: [0.46, 0.47, 0.68],
  after: [0.015, 0.26, 0.26],
  storm: [1, 0.57, 0.98],
}
const stops = [
  ['First light', 4.85, 'clear'],
  ['Mist', 5.96, 'mist'],
  ['Sunrise', 6.53, 'after'],
  ['Morning', 8.35, 'clear'],
  ['Midday', 12.22, 'clear'],
  ['Golden hour', 17.84, 'clear'],
  ['Sunset', 18.78, 'after'],
  ['Blue hour', 19.69, 'clear'],
  ['Night', 22.7, 'clear'],
]
const city = $('city'),
  skyFX = $('weatherLayer'),
  paint = skyFX.getContext('2d'),
  root = document.body
const phonePreview =
  window.self !== window.top && new URLSearchParams(location.search).get('preview') === 'phone'
root.classList.toggle('phonePreview', phonePreview)
const handset =
  phonePreview ||
  ((matchMedia('(any-pointer:coarse)').matches ||
    navigator.maxTouchPoints > 0 ||
    /iPhone|iPod/.test(navigator.userAgent)) &&
    Math.min(screen.width, screen.height, innerWidth, innerHeight) <= 540)
root.classList.toggle('handset', handset)
const query = new URLSearchParams(location.search),
  audio = makeSound()
let mapCamera = null,
  surveyIndex = -1
let place = clamp(parseInt(query.get('view')) || 0, 0, names.length - 1),
  hour = query.has('hour') ? clamp(+query.get('hour') || 0, 0, 23.99) : 19.78
let yaw = 0,
  elev = 0,
  magnify = 1,
  az = 0,
  tilt = 0,
  zoom = 1,
  wind = [...modes.clear],
  speed = 1,
  time = 0,
  season = 1,
  playing = false,
  muted = true,
  touring = false
let mode = 'balanced',
  renderer,
  meta,
  activeUntil = 0,
  idleID,
  lastChange = 0,
  photo = false,
  snapshot = false
let viewFPS = 0,
  frames = 0,
  fpsStart = 0,
  lastResize = 0,
  scaleFactor = 1
const stamp = (t) =>
  String(Math.floor(t) % 24).padStart(2, '0') +
  ':' +
  String(Math.floor(t * 60 + 0.00001) % 60).padStart(2, '0')
function poses(t) {
  const list = []
  for (let key of ['boat', 'speedboat', 'tram', 'combino', 'cable'])
    for (let a of meta.paths[key]) {
      const q = (t * 2) % a.length,
        i = Math.floor(q),
        A = a[i],
        B = a[(i + 1) % a.length]
      let u = q - i
      if (sqr(A[0] - B[0]) + sqr(A[2] - B[2]) > 900) u = 0
      const da = B[3] - A[3]
      // The Liberty Bridge shuttles follow the historical bridge centreline.
      const model = key === 'tram' ? (a === meta.paths.tram[0] ? 'tram47' : 'tram47b') : key
      list.push({
        key: model,
        pos: [mix(A[0], B[0], u), mix(A[1], B[1], u), mix(A[2], B[2], u)],
        yaw: A[3] + Math.atan2(sin(da), cos(da)) * u,
      })
    }
  return list
}
// Skip whole streets that are out of range or out of the picture.
function routeNear(points, eye, inside, range) {
  if (!points.ball) {
    let lo = [1e9, 1e9, 1e9],
      hi = [-1e9, -1e9, -1e9]
    for (const p of points)
      for (let j = 0; j < 3; j++) {
        lo[j] = Math.min(lo[j], p[j])
        hi[j] = Math.max(hi[j], p[j])
      }
    points.ball = [...lo.map((v, j) => (v + hi[j]) / 2), Math.hypot(...lo.map((v, j) => hi[j] - v)) / 2 + 4]
  }
  const [x, y, z, r] = points.ball,
    dx = x - eye[0],
    dy = y - eye[1],
    dz = z - eye[2]
  return dx * dx + dy * dy + dz * dz < sqr(range + r) && inside(dx, dy, dz, r)
}
// Walkers come after vehicles so the existing wake indices stay stable.
// Reserve the final slots for traffic. Slot zero belongs to the static mesh.
function appendWalkers(actors, eye, inside, t) {
  const paths = meta.paths.walk0
  if (!paths) return
  const candidates = []
  for (let k = 0; k < paths.length; k++) {
    const points = paths[k],
      length = points[points.length - 1][3]
    if (!routeNear(points, eye, inside, 520)) continue
    const count = Math.max(5, Math.round(length / (length > 950 ? 38 : 19)))
    for (let i = 0; i < count; i++) {
      const seed = 17 * k + 29 * i,
        speed = 1.26 + 0.029 * (seed % 7)
      const travel = t * speed
      const d = (((i + 0.56 + 0.178 * sin(seed * 1.912)) * length) / count + travel) % length
      let lo = 0,
        hi = points.length - 1
      while (hi - lo > 1) {
        const mid = (lo + hi) >> 1
        if (points[mid][3] <= d) lo = mid
        else hi = mid
      }
      const a = points[lo],
        b = points[hi],
        u = (d - a[3]) / (b[3] - a[3])
      const x = mix(a[0], b[0], u),
        y = mix(a[1], b[1], u),
        z = mix(a[2], b[2], u)
      const dx = x - eye[0],
        dy = y + 1 - eye[1],
        dz = z - eye[2],
        near = dx * dx + dy * dy + dz * dz
      if (near > 520 * 520 || !inside(dx, dy, dz, 3)) continue
      const phase = Math.floor(((travel * 8) / 1.2393 + seed) % 8)
      const key = 'walk' + (8 * (seed % 10) + phase)
      const beat = ((travel * 8) / 1.2393 + seed) % 8
      candidates.push({
        key,
        beat,
        pos: [x, y, z],
        yaw: Math.atan2(b[0] - a[0], b[2] - a[2]),
        near,
        visible: true,
      })
    }
  }
  candidates.sort((a, b) => a.near - b.near)
  for (
    let i = 0;
    i < Math.min(mode === 'eco' || handset ? 24 : 64, candidates.length) && actors.length < 85;
    i++
  ) {
    const actor = candidates[i]
    actors.push(actor)
  }
}
// Both directions on the measured lower banks. Use cumulative distance for
// even speed around the bends and only upload the nearest visible cars.
function appendCars(actors, eye, inside, t) {
  const seen = []
  for (const [lane, points] of meta.paths.car0.entries()) {
    if (!routeNear(points, eye, inside, 1200)) continue
    // The first four lanes are the open quay roads, the others are closed city loops.
    const quay = lane < 4,
      length = points[points.length - 1][3],
      count = Math.round(length / (quay ? 90 : 58))
    for (let i = 0; i < count; i++) {
      const seed = i * 41 + lane * 187
      const distance =
        (((i + 0.52 + 0.33 * sin(seed * 13.3)) * length) / count +
          t * (quay ? 10.9 + 0.14 * lane : 8.6 + 0.17 * (lane - 4))) %
        length
      let lo = 0,
        hi = points.length - 1
      while (hi - lo > 1) {
        const k = (lo + hi) >> 1
        if (points[k][3] > distance) hi = k
        else lo = k
      }
      const a = points[lo],
        b = points[hi],
        k = (distance - a[3]) / (b[3] - a[3])
      const x = mix(a[0], b[0], k),
        z = mix(a[2], b[2], k),
        y = a[1]
      const dx = x - eye[0],
        dy = y - eye[1],
        dz = z - eye[2],
        near = dx * dx + dy * dy + dz * dz
      if (near > 1200 * 1200 || !inside(dx, dy, dz, 5)) continue
      const key = 'car' + ((Math.imul(seed, 2654435761) >>> 29) & 7)
      const prev = points[Math.max(lo - 1, 0)],
        next = points[Math.min(hi + 1, points.length - 1)]
      const vx = mix(b[0] - prev[0], next[0] - a[0], k),
        vz = mix(b[2] - prev[2], next[2] - a[2], k)
      seen.push({ key, pos: [x, y, z], yaw: Math.atan2(vx, vz), roll: distance / 0.33, near, visible: true })
    }
  }
  seen.sort((a, b) => a.near - b.near)
  for (
    let i = 0;
    i < Math.min(mode === 'eco' ? 12 : handset ? 30 : 44, seen.length) && actors.length < 127;
    ++i
  ) {
    const item = seen[i]
    actors.push(item)
  }
}
// Elisabeth Bridge, one lane each way. Added before the walkers, so the
// bridge keeps its traffic when a busy pavement fills the other slots.
function appendBridgeCars(actors, eye, inside, t) {
  const seen = [],
    points = meta.paths.elisabeth?.[0]
  if (!points || Math.hypot(465 - eye[0], 876 - eye[2]) > 1500) return
  const length = points[points.length - 1][3],
    count = Math.round(length / 31)
  for (let i = 0; i < count; i++) {
    const distance = (((i + 0.52 + 0.3 * sin(i * 13.3)) * length) / count + t * 9.4) % length
    let lo = 0,
      hi = points.length - 1
    while (hi - lo > 1) {
      const k = (lo + hi) >> 1
      if (points[k][3] > distance) hi = k
      else lo = k
    }
    const a = points[lo],
      b = points[hi],
      k = (distance - a[3]) / (b[3] - a[3])
    const pos = [0, 1, 2].map((j) => mix(a[j], b[j], k)),
      [dx, dy, dz] = pos.map((v, j) => v - eye[j]),
      near = dx * dx + dy * dy + dz * dz
    if (near > 1200 * 1200 || !inside(dx, dy, dz, 5)) continue
    const prev = points[Math.max(lo - 1, 0)],
      next = points[Math.min(hi + 1, points.length - 1)]
    const yaw = Math.atan2(mix(b[0] - prev[0], next[0] - a[0], k), mix(b[2] - prev[2], next[2] - a[2], k))
    seen.push({
      key: 'car' + ((Math.imul(i * 41 + 7, 2654435761) >>> 29) & 7),
      pos,
      yaw,
      near,
      visible: true,
    })
  }
  seen.sort((a, b) => a.near - b.near)
  for (const item of seen.slice(0, mode === 'eco' ? 8 : 22)) {
    if (actors.length >= 58) break
    actors.push(item)
  }
}
// Runners on the red track and the running path of Margaret Island. They
// have their own routes and take at most twelve actor slots.
function appendRunners(actors, eye, inside, t) {
  const seen = []
  for (const [k, points] of (meta.paths.run0 || []).entries()) {
    const total = points[points.length - 1][3],
      count = k < 3 ? 3 : Math.max(4, Math.floor(total / 95))
    for (let i = 0; i < count; i++) {
      const seed = 13 * k + 7 * i,
        travel = t * (2.9 + 0.13 * (seed % 6)),
        d = (((i + 0.31 * sin(seed * 2.3) + 1) * total) / count + travel) % total
      let lo = 0,
        hi = points.length - 1
      while (hi - lo > 1) {
        const j = (lo + hi) >> 1
        if (points[j][3] > d) hi = j
        else lo = j
      }
      const a = points[lo],
        b = points[hi],
        u = (d - a[3]) / Math.max(0.001, b[3] - a[3])
      const pos = [mix(a[0], b[0], u), a[1], mix(a[2], b[2], u)],
        dx = pos[0] - eye[0],
        dy = pos[1] + 1 - eye[1],
        dz = pos[2] - eye[2]
      const near = dx * dx + dy * dy + dz * dz
      if (near > 760 * 760 || !inside(dx, dy, dz, 2)) continue
      const key = 'run' + (8 * (seed % 3) + Math.floor(((travel * 8) / 2.35 + seed * 3) % 8))
      // The stadium comes first when there are more runners than slots.
      seen.push({
        key,
        pos,
        yaw: Math.atan2(b[0] - a[0], b[2] - a[2]),
        near: k < 3 ? near * 0.3 : near,
        visible: true,
      })
    }
  }
  seen.sort((a, b) => a.near - b.near)
  for (let i = 0; i < Math.min(12, seen.length) && actors.length < 57; i++) {
    actors.push(seen[i])
  }
}
// Whole turns added to a car's heading change nothing but tell the shader how
// far the wheels have rolled, in 32 steps. Speed 9.4 m/s where no distance is given.
const isCar = (a) => /^car\d/.test(a.key)
function actorYaw(a, t) {
  if (!isCar(a)) return a.yaw
  const turn = (a.roll ?? (t * 9.4) / 0.33) / (2 * pi)
  return Math.atan2(sin(a.yaw), cos(a.yaw)) + 2 * pi * Math.floor((turn - Math.floor(turn)) * 32)
}
function localPoint(p, a, x, z) {
  return [p[0] + x * cos(a) + z * sin(a), p[1], p[2] + z * cos(a) - x * sin(a)]
}
function appendLive(actors, eye, inside, t) {
  const road = meta.paths.chain
  if (Math.hypot(road[0] - eye[0], road[2] - eye[2]) < 1150) {
    for (const s of [-1, 1])
      for (const start of [0, 100, 179, 248, 352, 431]) {
        const a = (t * (6.8 + 0.47 * s) + start + 128 * s) / 486
        const pos = localPoint(road, road[3], ((a - Math.floor(a)) * 486 - 243) * s, 1.8 * s)
        if (!inside(pos[0] - eye[0], pos[1] - eye[1], pos[2] - eye[2], 9)) continue
        const key = start === 179 ? (s > 0 ? 'chainbus' : 'chainreturn') : 'taxi'
        actors.push({ key, pos, yaw: road[3] + (s < 0 ? pi : 0), visible: true })
      }
  }
  for (const [stage, seed] of [
    [meta.paths.stageA, 18],
    [meta.paths.stageB, 41],
  ]) {
    if (Math.hypot(stage[0] - eye[0], stage[2] - eye[2]) > 160) continue
    for (let i = 0; i < 22; i++) {
      const pos = localPoint(
        stage,
        stage[3],
        ((i % 5) - 2) * 1.43 + 0.53 * sin(i * 3.77 + seed),
        3.69 + Math.floor(i / 5) * 1.67 + 0.45 * cos(7.4 * i)
      )
      if (!inside(pos[0] - eye[0], pos[1] + 1 - eye[1], pos[2] - eye[2], 2.3)) continue
      const phase = Math.floor(t * (7.4 + 0.18 * (i % 4)) + i * 5.3) % 16
      const key = 'dance' + (16 * ((i * 5 + seed) % 8) + phase)
      actors.push({
        key,
        beat: t * (7.4 + 0.18 * (i % 4)) + i * 5.3,
        pos,
        yaw: stage[3] + pi + 0.656 * sin(i * 4.27 + seed),
        visible: true,
      })
    }
  }
}
function frame(dt) {
  const actors = poses(time)
  if (isCrossing()) {
    const v = riverlightPose(film.seconds, city.width / city.height)
    actors[0].pos = v.craft
    actors[0].yaw = v.yaw
  }
  if (ride >= 0) mapCamera = rideCamera(actors)
  const [, base, aim, fov0] = mapCamera || scenes[place],
    vec = base.map((v, i) => v - aim[i])
  // Keep the castle orbit over the river. Rise above the roofs on either bank.
  const castle = place === 2 && !mapCamera
  const radius = Math.hypot(...vec),
    basePitch = Math.asin(vec[1] / radius)
  const ease = 1 - Math.exp(-dt * 12)
  zoom = mix(zoom, magnify, ease)
  const range = radius * zoom
  const floorY = castle
    ? 26 + 40 * clamp(Math.abs(range - radius) / 100, 0, 1)
    : mapCamera?.[4] || ride >= 0
      ? 0.8
      : 3.4
  const low = Math.asin(clamp((floorY - aim[1]) / range, -0.99, 0.99))
  const pitch = castle ? Math.max(basePitch, low) : basePitch
  // Stop accumulating drag at the limit so a reverse drag responds immediately.
  if (castle) {
    yaw = clamp(yaw, -0.68, 0.28)
    elev = Math.max(elev, low - pitch)
  }
  az = mix(az, yaw, ease)
  tilt = mix(tilt, elev, ease)
  const drift = $('drift').checked && !photo && !mapCamera ? (place >= 20 ? 0.37 : 1) : 0,
    t = time - lastChange
  const turn =
    az + drift * 0.022 * sin(t * 0.24) + (touring ? (place >= 20 ? 0.11 : 0.25) * (t / 9 - 0.5) : 0)
  const bearing = Math.atan2(vec[0], vec[2]) + (castle ? clamp(turn, -0.68, 0.28) : turn)
  const polar = clamp(
    pitch + tilt + drift * 0.005 * sin(t * 0.35),
    low,
    mapCamera?.[4] ? pi * 0.5 - 0.00001 : 1.15
  )
  const eye = [
    aim[0] + range * cos(polar) * sin(bearing),
    aim[1] + range * sin(polar),
    aim[2] + range * cos(polar) * cos(bearing),
  ]
  const forward = unit(aim.map((v, i) => v - eye[i]))
  let right = unit(cross(forward, [0, 1, 0])),
    up = cross(right, forward)
  const bankAngle = (mapCamera?.[5] || 0) * Math.exp(-4 * (az * az + tilt * tilt)) + rad * film.bank
  if (bankAngle) {
    const x = right,
      y = up,
      a = bankAngle
    right = x.map((v, i) => v * cos(a) + y[i] * sin(a))
    up = y.map((v, i) => v * cos(a) - x[i] * sin(a))
  }
  const aspect = city.width / city.height
  // A tall screen gets its own framing. Keep both Parliament wings and
  // enough of the opposite bank in view, even with the browser bars open.
  const narrow = aspect < 0.85
  const composition = narrow
    ? ride === 0
      ? 1.41
      : ride === 1
        ? 1.54
        : place === 7
          ? 1.45
          : handset && place === 0
            ? 1.37
            : 1.08
    : 1.46
  const fy =
      Math.tan((fov0 * pi) / 360) * Math.max(1, Math.min(3.45, (mapCamera?.[4] || composition) / aspect)),
    fx = fy * aspect
  const fov = (Math.atan(fy) * 360) / pi
  const d = ((hour - 12.95) * pi) / 12,
    lat = 47.5 * rad,
    decl = [0.14, 0.024, -0.096, -0.235][Math.round(season)]
  const sun = unit([
    -sin(d) * cos(decl),
    sin(lat) * sin(decl) + cos(lat) * cos(d) * cos(decl),
    sin(lat) * cos(d) * cos(decl) - cos(lat) * sin(decl),
  ])
  let weather = $('weather').value
  if (weather === 'auto') weather = ['clear', 'mist', 'drizzle', 'storm', 'after'][Math.floor(time / 21) % 5]
  wind = wind.map((x, j) => mix(x, modes[weather][j], 1 - Math.exp(-dt * 1.64)))
  const snow = wind[0] * clamp(season - 2, 0, 1),
    rain = wind[0] - snow,
    fog = wind[1],
    cloud = wind[2]
  const flash = reduced ? 0 : Math.max(0, 1 - (time % 16.86) * 2.7) * Math.max(0, rain - 0.81) * 1.25
  const tiles = [],
    shadowTiles = [],
    mirrorTiles = []
  const rx = Math.hypot(1, fx),
    ry = Math.hypot(1, fy),
    sx = eye[0],
    sy = eye[1],
    sz = eye[2]
  function inside(x, y, z, r) {
    let D = forward[0] * x + forward[1] * y + forward[2] * z
    return (
      D >= -r &&
      Math.abs(right[0] * x + right[1] * y + right[2] * z) <= D * fx + r * rx &&
      Math.abs(up[0] * x + up[1] * y + up[2] * z) <= D * fy + r * ry
    )
  }
  const focus = eye.map((x, i) => x + forward[i] * Math.min(range, range > 1500 ? 1500 : 650)),
    fr = clamp(range * 0.76, 68, 2100)
  const push = (list, a, b) => {
    const prev = list[list.length - 1]
    if (prev && prev[0] + prev[1] === a) prev[1] += b
    else list.push([a, b])
  }
  for (let k = 0; k < meta.tiles.length; k++) {
    const [a, b, x, y, z, r, mx] = meta.tiles[k],
      dx = x - sx,
      dy = y - sy,
      dz = z - sz
    const near = dx * dx + dy * dy + dz * dz
    // Keep the same road, roof and tree detail across the four north-up views.
    const reach = mapCamera?.[4] && polar > 1.4 && mx >= 1800 && mode !== 'eco' ? Math.max(1.45 * sy, mx) : mx
    if (mx > 0 && near > sqr(reach * (mode === 'eco' ? 0.8 : 1) + r)) continue
    if (inside(dx, dy, dz, r)) {
      push(tiles, a, b)
    }
    if (inside(dx, -y - sy, dz, r + 18) && near < sqr(2400 + r)) push(mirrorTiles, a, b)
    if (sqr(x - focus[0]) + sqr(z - focus[2]) < sqr(fr * 1.45 + r + 90)) push(shadowTiles, a, b)
  }
  for (const a of actors) {
    const [x, y, z] = a.pos
    a.visible = inside(x - sx, y - sy, z - sz, 58) || inside(x - sx, -y - sy, z - sz, 58)
  }
  railFleet(actors, eye, inside, time, 0, fy)
  appendBridgeCars(actors, eye, inside, time)
  // Reserve the island runners before filling the pedestrian slots.
  appendRunners(actors, eye, inside, time)
  appendWalkers(actors, eye, inside, time)
  appendLive(actors, eye, inside, time)
  appendCars(actors, eye, inside, time)
  actors.length = Math.min(actors.length, 127) // slot zero of the 128 is the city itself
  return folkSplit({
    crossing: isCrossing(),
    shotTime: film.seconds,
    eye,
    forward,
    up,
    right,
    range,
    fov,
    sun,
    time,
    hour,
    rain,
    fog,
    cloud,
    snow,
    season,
    flash,
    gi: $('indirect').checked,
    actors,
    tiles,
    shadowTiles,
    mirrorTiles,
    msaa: mode !== 'eco' && city.width <= 2640 && (!handset || (!snapshot && scaleFactor > 0.85)),
  })
}
function resolution(force = false) {
  const scale = Math.min(devicePixelRatio || 1, mode === 'ultra' ? 2 : handset ? 1.8 : 1.65)
  const caps = handset
    ? { eco: 1000, cinema: 1480, balanced: 1440, ultra: 1920 }
    : { eco: 1152, cinema: 2048, balanced: 1750, ultra: 2496 }
  const max = force ? (handset ? 2160 : 2560) : caps[mode] * scaleFactor
  const f = Math.min(force ? 3 : scale, max / Math.max(innerWidth, innerHeight))
  const w = Math.max(4, Math.round(innerWidth * f)),
    h = Math.max(4, Math.round(innerHeight * f))
  if (city.width !== w || city.height !== h) {
    city.width = skyFX.width = w
    city.height = skyFX.height = h
  }
}
let clearingSky = false
function particles(f) {
  if (f.rain <= 0.025 && f.snow <= 0.025 && !clearingSky) return
  clearingSky = f.rain > 0.025 || f.snow > 0.025
  const c = paint,
    w = skyFX.width,
    h = skyFX.height
  c.clearRect(0, 0, w, h)
  const t = f.time,
    r = f.rain,
    s = f.snow
  if (r > 0.025) {
    c.lineCap = 'round'
    for (let z = 0; z < 3; z++) {
      c.strokeStyle = 'rgba(211,229,248,' + r * (0.23 - 0.04 * z) + ')'
      c.lineWidth = ((0.68 + 0.61 * z) * w) / 1550
      c.beginPath()
      for (let i = 0; i < 1530 * r; i++) {
        const Y = (i * 1589.32 + t * (836 + z * 414 + 75 * sin(i * 31.4))) % (h + 100),
          X = (w + 80 + ((i * 4429.42 + z * 181.4 - t * (185 + z * 31)) % (w + 80))) % (w + 80)
        c.moveTo(X - 20, Y - 60)
        c.lineTo(X - 20 - 3 - z, Y - 46 + 7 * z)
      }
      c.stroke()
    }
  }
  if (s > 0.025) {
    for (let i = 0; i < 880 * s; i++) {
      const x = ((w * 7 + ((i * 947.1 + 22 * sin(1.63 * t + i) - t * 12) % (w + 16))) % (w + 16)) - 8,
        y = ((i * 749 + t * (42 + 9 * (i % 9))) % (h + 40)) - 20
      c.fillStyle = 'rgba(254,252,249,' + (0.35 + 0.06 * (i % 9)) + ')'
      c.beginPath()
      c.arc(x, y, 0.55 + 0.3 * (i % 9), 0, 2 * pi)
      c.fill()
    }
  }
}

// Detailed bodies for everyone within 25 m of the camera; the light figures
// stay further away. The posture here follows Budapest/src/People.h, so a
// wearer keeps the same clothes, stance and stride when the swap happens.
const FOLK_REACH = 25,
  FOLK_MAX = 96,
  FOLK_FLOATS = 180 // 45 vec4 per person
const folkLooks = new Map()
function folkShade(c, t) {
  return [16, 8, 0].reduce((a, s) => a | (Math.min(255, Math.floor(((c >> s) & 255) * t)) << s), 0)
}
function folkBlend(c, d, t) {
  return [16, 8, 0].reduce((a, s) => a | (Math.round(mix((c >> s) & 255, (d >> s) & 255, t)) << s), 0)
}
// pose: walk, rest, seat or dance.
function folkLook(id, pose) {
  const tag = pose + id
  let l = folkLooks.get(tag)
  if (l) return l
  const key = (Math.imul(id, 2654435761) + 34587) >>> 0
  const walk = pose === 'walk',
    rest = pose === 'rest',
    seat = pose === 'seat',
    street = walk || rest
  const skin = [0xc78963, 0x8b523d, 0xe6b192, 0xae7153, 0x724432, 0xe0a47e, 0xd19a76][(key >>> 14) % 7]
  const locks = [0x312224, 0x78422b, 0x261e20, 0x50332b, 0xb48958, 0x221e1e, 0x87472a, 0x43342d][
    (key >>> 9) % 8
  ]
  let shirt = [
    0x752c3c, 0x242529, 0x343c4d, 0xe8ded2, 0x583c4c, 0xb17744, 0x677689, 0x28413b, 0x302d33, 0xb8afa2,
  ][(key >>> 16) % 10]
  let jeans = [0x2a3041, 0x404458, 0x28242e, 0x49617b, 0x63524c][(key >>> 6) % 5]
  const fitted = (key >>> 25) & 1,
    sleeveless = fitted && !street && id % 3,
    jacket = street || (!sleeveless && (key >>> 20) % 3 === 0)
  const dress = sleeveless && !seat && (key >>> 12) % 3 === 1
  const suit = street && !fitted && (key >>> 3) % 3 === 0,
    coat = street && !suit && (key >>> 6) % 4 === 1,
    hat = street && (key >>> 13) % 6 === 0
  if (suit) {
    shirt = key & 4 ? 0x20242e : 0x3a3d42
    jeans = shirt
  }
  if (coat) shirt = [0x8a6a48, 0x2b2e38, 0x5c2630, 0x6b6a5e][(key >>> 10) % 4]
  const lining = suit ? 0xf1eee6 : key & 2 ? 0xd1c9b9 : 0x27272c,
    felt = [0x2a2723, 0x6a5440, 0x3b424c, 0xc9b58d][(key >>> 18) % 4]
  const beard = !fitted && (key >>> 7) % 3 === 0,
    cut = (key >>> 11) % 5
  const mesh = fitted
    ? dress
      ? 7
      : coat
        ? 6
        : jacket
          ? 5
          : sleeveless
            ? 8
            : 9
    : suit
      ? 3
      : coat
        ? 2
        : jacket
          ? id & 1
          : 4
  // Order of Mat in Folk.h.
  const paint = [
    skin,
    locks,
    shirt,
    dress ? folkShade(skin, 0.73) : jeans,
    id % 4 ? 0x352e31 : 0xc4b59e,
    id % 3 ? 0xd8cfbc : 0x28242a,
    lining,
    folkShade(shirt, 0.65),
    folkBlend(skin, 0xa9444e, 0.46),
    0xe6dfd6,
    0x3b2317,
    folkShade(locks, 0.8),
    beard ? folkShade(locks, 1.34) : skin,
    0xe1b96d,
    key & 8 ? 0x7a1f2b : 0x1f3556,
    felt,
    folkShade(felt, 0.6),
    0x4a3b30,
    0x30262a,
    0x5c4936,
  ]
  let parts = 1
  if (hat) parts |= 1 << 1
  if (street && key % 3 === 1) parts |= 1 << 2
  if (suit) parts |= 1 << 3
  if (id % 3 === 1) parts |= 1 << 4
  if (cut === 1) parts |= 1 << 5
  if (cut === 4) parts |= 1 << 6
  if (cut === 2) parts |= 1 << 7
  if (fitted) parts |= 1 << 8
  const packed = new Uint32Array(20)
  paint.forEach((c, i) => (packed[i] = (c >> 16) | (c & 0xff00) | ((c & 255) << 16)))
  l = {
    key,
    fitted,
    parts,
    mesh,
    packed,
    scale: seat ? 1 : 0.913 + 0.015 * ((key >>> 17) % 11),
    breadth: (fitted ? 0.885 : 0.993) + 0.029 * ((key >>> 5) % 5),
    seed: (key >>> 20) * 0.014,
    mode: (key >>> 8) % 6,
    pose,
  }
  folkLooks.set(tag, l)
  return l
}
const fAdd = (a, b) => [a[0] + b[0], a[1] + b[1], a[2] + b[2]],
  fSub = (a, b) => [a[0] - b[0], a[1] - b[1], a[2] - b[2]],
  fMul = (a, s) => [a[0] * s, a[1] * s, a[2] * s]
const fUp = [0, 1, 0],
  fDown = [0, -1, 0]
const fYaw = (v, a) => {
  const s = sin(a),
    c = cos(a)
  return [v[0] * c + v[2] * s, v[1], v[2] * c - v[0] * s]
}
// A rotation is three columns: where the rest X, Y and Z axes end up.
const fTurn = (R, v) => [
  R[0][0] * v[0] + R[1][0] * v[1] + R[2][0] * v[2],
  R[0][1] * v[0] + R[1][1] * v[1] + R[2][1] * v[2],
  R[0][2] * v[0] + R[1][2] * v[1] + R[2][2] * v[2],
]
const fThen = (A, B) => B.map((c) => fTurn(A, c))
const fSpin = (a) => [fYaw([1, 0, 0], a), [0, 1, 0], fYaw([0, 0, 1], a)]
// The shortest rotation that takes direction a to direction b.
function fAim(a, b) {
  const v = cross(a, b),
    c = dot(a, b)
  if (c < -0.9995)
    return [
      [1, 0, 0],
      [0, -1, 0],
      [0, 0, -1],
    ]
  const k = 1 / (1 + c)
  return [
    [1, 0, 0],
    [0, 1, 0],
    [0, 0, 1],
  ].map((e) => {
    const w = cross(v, e),
      u = cross(v, w)
    return [e[0] + w[0] + u[0] * k, e[1] + w[1] + u[1] * k, e[2] + w[2] + u[2] * k]
  })
}
// Thirteen bones in model space, each as [rotation, rest pivot, posed pivot].
function folkRig(l, phase) {
  const { key, fitted, seed, mode, scale, breadth } = l
  const walk = l.pose === 'walk',
    seat = l.pose === 'seat',
    dance = l.pose === 'dance'
  const a = dance ? phase * 5.88 + 1.41 * sin(seed) + 0.21 * sin(0.94 * phase + seed) : walk ? phase : 0
  const beat = sin(a),
    rock = walk ? sin(seed) : sin(0.5 * a + seed),
    stride = cos(a),
    slow = walk ? sin(seed) : sin(0.247 * a + seed)
  const sway = dance
    ? (0.057 + 0.012 * (mode % 4)) * rock + 0.017 * slow
    : walk
      ? 0.023 * beat
      : 0.054 * sin(seed)
  const twist = dance ? 0.28 * cos(0.5 * a + seed) + 0.23 * slow : walk ? 0.135 * stride : 0.23 * sin(seed)
  const H = [
    sway,
    seat
      ? 0.576
      : dance
        ? 0.873 + (0.019 + 0.009 * (mode % 3)) * beat
        : walk
          ? 0.907 - 0.036 * stride * stride
          : 0.918,
    dance ? 0.032 * stride : 0,
  ]
  const S = fAdd(H, [
    dance ? -0.081 * rock + 0.046 * slow : walk ? -0.009 * beat : seat ? 0 : -0.026 * sin(seed),
    0.493 + 0.006 * ((key >>> 11) % 6),
    seat ? 0.09 : dance ? 0.054 + 0.042 * stride : walk ? 0.055 : 0.074,
  ])
  const tilt = dance ? 0.144 * sin(a * 0.5 + seed + 0.4) : walk ? -0.039 * beat : 0.092 * sin(seed)
  const x = fYaw([1, 0, 0], twist),
    tx = fAdd(fMul(x, cos(tilt)), fMul(fUp, sin(tilt)))
  const bw = clamp(breadth / (fitted ? 0.943 : 1.051), 0.93, 1.07)
  const bones = new Array(13)
  const pt = -0.3 * twist
  bones[0] = [[fMul(fYaw([1, 0, 0], pt), bw), fUp, fYaw([0, 0, 1], pt)], [0, 0.918, 0], H]
  const spine = fSub(S, H),
    U = unit(spine),
    X = unit(fSub(tx, fMul(U, dot(tx, U)))),
    Z = cross(X, U)
  bones[1] = [[fMul(X, bw), fMul(U, Math.hypot(...spine) / 0.492), Z], [0, 1.41, 0], S]
  // Head.
  const nod = dance ? 0.141 * stride - 0.074 + 0.106 * slow : seat ? 0.112 : 0.046 + 0.043 * sin(seed)
  const headYaw = twist * 0.72 + 0.43 * sin(seed + (dance ? a * 0.31 : 0)) + 0.081 * slow
  const h = fAdd(fAdd(S, fMul(fUp, 0.187 + (dance ? 0.009 * beat : 0))), fMul(fYaw([0, 0, 1], twist), 0.032))
  let hx = fYaw([1, 0, 0], headYaw),
    hz = fYaw([0, 0, 1], headYaw),
    hy = fAdd(fMul(fUp, cos(nod)), fMul(hz, sin(nod)))
  hz = cross(hx, hy)
  const roll = 0.53 * tilt + 0.036 * slow
  hx = fAdd(fMul(hx, cos(roll)), fMul(hy, sin(roll)))
  hy = cross(hz, hx)
  bones[2] = [[fMul(hx, fitted ? 0.95 : 1), fMul(hy, 0.96 + 0.01 * (key % 5)), hz], [0, 1.597, 0.035], h]
  const w = fitted ? 0.164 : 0.19
  for (const s of [-1, 1]) {
    const side = s < 0 ? 0 : 1
    // Arms.
    const wave = sin(a * 0.5 + s + seed),
      lead = s * (key & 1 ? 1 : -1) > 0
    const raised = dance && (mode === 2 || (mode === 4 && lead))
    const root = fAdd(fAdd(S, fMul(tx, s * w * bw)), [
      0,
      -0.045 + (raised ? 0.034 : dance ? s * 0.023 * rock : walk ? -0.012 * s * beat : 0),
      0,
    ])
    const arm = raised
      ? [s * (0.48 + 0.25 * wave), 0.63 + 0.42 * beat + 0.17 * s * rock, 0.24 + 0.24 * slow]
      : dance
        ? [s * (0.31 + 0.18 * wave + (mode === 3 ? 0.47 : 0)), -0.81, 0.12 + 0.31 * stride]
        : [s * 0.175, -1, walk ? -0.38 * s * stride - 0.14 : seat ? 0.23 : -0.11]
    const fore = raised
      ? [s * 0.49 * wave, 1, 0.19 + 0.36 * stride + 0.12 * s * rock]
      : dance
        ? mode === 0
          ? [-0.16 * s, -0.84, 0.45 + 0.29 * wave]
          : [-0.42 * s, 0.24 + 0.63 * wave + (mode === 1 && lead ? 0.61 : 0), 0.67 + 0.27 * slow]
        : seat
          ? [-0.29 * s, -0.49, 1]
          : walk
            ? [0.012 * s, -1, 0.27 - 0.47 * s * stride]
            : [-0.19 * s, -0.82, lead ? 1.43 : 0.42]
    const upperDir = fYaw(unit(arm), twist),
      foreDir = fYaw(unit(fore), twist)
    const R1 = fThen(fAim(fDown, upperDir), fSpin(twist)),
      R2 = fThen(fAim(upperDir, foreDir), R1)
    bones[3 + side * 2] = [R1, [s * w, 1.36, 0], root]
    bones[4 + side * 2] = [R2, [s * w, 1.065, 0], fAdd(root, fMul(upperDir, 0.295))]
    // Legs: the same footfall and knee solution as the light figure.
    let u = a / (2 * pi) + (s < 0 ? 0.5 : 0)
    u -= Math.floor(u)
    const swing = Math.max(0, (u - 0.56) / 0.44),
      reach = 0.347 / scale
    let advance = walk
      ? reach * (u < 0.56 ? 1 - (2 * u) / 0.56 : -cos(pi * swing))
      : seat
        ? 0.391
        : s * (dance ? 0.079 : 0.119 * sin(seed * 2))
    const step = Math.max(0, -s * rock)
    let lift = walk ? 0.119 * sin(pi * swing) * (1.19 - 0.55 * swing) : dance ? 0.067 * step : 0
    if (dance) advance += s * (0.046 * slow + 0.083 * step * beat)
    const pitch = walk ? -0.46 * sin(2 * pi * swing) * sin(pi * swing) : dance ? -0.25 * step : 0
    lift = Math.max(lift, -0.205 * pitch, 0.081 * pitch)
    const ankle = [
      s * (walk ? 0.072 : dance ? 0.137 + 0.052 * step : 0.097 + 0.019 * slow),
      0.089 + lift,
      advance,
    ]
    const joint = fAdd(H, fMul(fYaw([1, 0, 0], -twist * 0.69), s * 0.093))
    const span = fSub(ankle, joint),
      axis = unit(span)
    const bend = unit(
      fAdd(fSub([0, 0, 1], fMul(axis, axis[2])), fMul([1, 0, 0], s * (dance ? 0.23 + 0.12 * rock : 0.086)))
    )
    const knee = fAdd(
      fMul(fAdd(joint, ankle), 0.5),
      fMul(bend, Math.sqrt(Math.max(0, 0.427 * 0.427 - dot(span, span) * 0.25)))
    )
    const turned = fSpin(-twist * 0.45)
    const limb = (from, to) => {
      const d = fSub(to, from),
        R = fThen(fAim(fDown, unit(d)), turned)
      R[1] = fMul(R[1], Math.hypot(...d) / 0.427)
      return R
    }
    bones[7 + side * 3] = [limb(joint, knee), [s * 0.092, 0.918, 0], joint]
    bones[8 + side * 3] = [limb(knee, ankle), [s * 0.092, 0.491, 0], knee]
    const toe = fAdd(fMul(fYaw([0, 0, 1], s * 0.113), cos(pitch)), fMul(fUp, sin(pitch))),
      across = fYaw([1, 0, 0], s * 0.113)
    bones[9 + side * 3] = [[across, cross(toe, across), toe], [s * 0.092, 0.064, 0], ankle]
  }
  return bones
}
// Fill one instance: bone rows in world space, palette and visible parts.
function folkWrite(floats, words, slot, item) {
  const l = item.look,
    base = slot * FOLK_FLOATS,
    k = l.scale
  const c = cos(item.yaw),
    s = sin(item.yaw),
    pos = item.pos
  const bones = folkRig(l, item.phase)
  for (let b = 0; b < 13; b++) {
    const [R, rest, posed] = bones[b]
    const t = fSub(posed, fTurn(R, rest))
    const cols = R.map((v) => [(v[0] * c + v[2] * s) * k, v[1] * k, (v[2] * c - v[0] * s) * k])
    const move = [(t[0] * c + t[2] * s) * k + pos[0], t[1] * k + pos[1], (t[2] * c - t[0] * s) * k + pos[2]]
    for (let row = 0; row < 3; row++)
      floats.set([cols[0][row], cols[1][row], cols[2][row], move[row]], base + b * 12 + row * 4)
  }
  words.set(l.packed, base + 156)
  floats.set([l.parts, 0, 0, 0], base + 176)
}
let folkData = null
// Choose who gets a detailed body this frame, take the walkers and dancers
// among them out of the light list, and mark baked figures to be hidden.
function folkSplit(f) {
  const F = meta.folk
  if (!F) return f
  const eye = f.eye,
    reach = FOLK_REACH * FOLK_REACH
  const away = (p) => (p[0] - eye[0]) ** 2 + (p[1] + 1 - eye[1]) ** 2 + (p[2] - eye[2]) ** 2
  const seen = []
  for (const a of f.actors) {
    const m = /^(walk|dance)(\d+)$/.exec(a.key)
    if (!m) continue
    const d = away(a.pos)
    if (d >= reach) continue
    const n = +m[2],
      walking = m[1] === 'walk',
      per = walking ? 8 : 16,
      wardrobe = Math.floor(n / per)
    const look = folkLook((walking ? F.walkIds : F.danceIds)[wardrobe], m[1])
    const beat = a.beat ?? n % per
    seen.push({
      d,
      actor: a,
      look,
      pos: a.pos,
      yaw: a.yaw,
      // Dancers keep an unwrapped beat: the slow sway has no jump at a loop's end.
      phase: walking ? (beat / 8) * 2 * pi : (4 * pi * beat) / (5.88 * 16),
    })
  }
  for (const [x, y, z, yaw, id, mode, tag] of F.people) {
    const pos = [x, y, z],
      d = away(pos)
    if (d < reach) seen.push({ d, tag, look: folkLook(id, mode === 3 ? 'seat' : 'rest'), pos, yaw, phase: 0 })
  }
  seen.sort((a, b) => a.d - b.d)
  const near = seen.slice(0, FOLK_MAX).sort((a, b) => a.look.mesh - b.look.mesh)
  const hide = new Uint32Array(4),
    taken = new Set(),
    batches = []
  folkData ??= new Float32Array(FOLK_MAX * FOLK_FLOATS)
  const words = new Uint32Array(folkData.buffer)
  near.forEach((item, slot) => {
    if (item.actor) {
      taken.add(item.actor)
    } else hide[item.tag >>> 5] |= 1 << (item.tag & 31)
    folkWrite(folkData, words, slot, item)
    const last = batches[batches.length - 1]
    if (last && last[0] === item.look.mesh) last[2]++
    else batches.push([item.look.mesh, slot, 1])
  })
  if (taken.size) f.actors = f.actors.filter((a) => !taken.has(a))
  f.folk = { data: folkData, count: near.length, batches, hide }
  return f
}
function folkBuffers(assets) {
  const F = assets.meta.folk,
    bytes = assets.folk,
    split = F.vertices * 20
  return { verts: bytes.subarray(0, split), index: bytes.subarray(split, split + F.indices * 2), F }
}
// WebGPU: one storage buffer of poses, one instanced draw per body.
async function folkGPU(D, assets, layouts, module, format) {
  const { verts, index, F } = folkBuffers(assets),
    U = GPUBufferUsage
  const buffer = (data, usage) => {
    const b = D.createBuffer({ size: (data.byteLength + 3) & ~3, usage: usage | U.COPY_DST })
    const whole = data.byteLength & 3 ? new Uint8Array((data.byteLength + 3) & ~3) : data
    if (whole !== data) whole.set(data)
    D.queue.writeBuffer(b, 0, whole)
    return b
  }
  const vb = buffer(verts, U.VERTEX),
    ib = buffer(index, U.INDEX)
  const poses = D.createBuffer({ size: FOLK_MAX * FOLK_FLOATS * 4, usage: U.STORAGE | U.COPY_DST })
  const own = D.createBindGroupLayout({
    entries: [{ binding: 0, visibility: GPUShaderStage.VERTEX, buffer: { type: 'read-only-storage' } }],
  })
  const none = D.createBindGroupLayout({ entries: [] })
  const group = D.createBindGroup({ layout: own, entries: [{ binding: 0, resource: { buffer: poses } }] })
  const empty = D.createBindGroup({ layout: none, entries: [] })
  const data = [
    {
      arrayStride: 20,
      attributes: [
        { shaderLocation: 0, offset: 0, format: 'float32x3' },
        { shaderLocation: 1, offset: 12, format: 'snorm8x4' },
        { shaderLocation: 2, offset: 16, format: 'uint8x4' },
      ],
    },
  ]
  const cache = new Map()
  function pipe(kind, samples, colour) {
    const tag = kind + ' ' + samples + ' ' + colour
    if (!cache.has(tag))
      cache.set(
        tag,
        D.createRenderPipeline({
          layout: D.createPipelineLayout({
            bindGroupLayouts: [layouts[0], kind === 0 ? none : layouts[1], own],
          }),
          vertex: { module, entryPoint: ['folkSunVS', 'folkReflectVS', 'folkWorldVS'][kind], buffers: data },
          fragment: {
            module,
            entryPoint: kind === 0 ? 'shadowFS' : 'surfaceFS',
            targets: kind === 0 ? [] : [{ format: colour }],
          },
          primitive: { topology: 'triangle-list', cullMode: 'none' },
          depthStencil: {
            format: kind === 0 ? 'depth32float' : 'depth24plus',
            depthWriteEnabled: true,
            depthCompare: kind === 0 ? 'less' : 'greater-equal',
            depthBias: kind === 0 ? 1 : 0,
            depthBiasSlopeScale: kind === 0 ? 1.65 : 0,
          },
          multisample: { count: samples },
        })
      )
    return cache.get(tag)
  }
  // Build every variant up front so the first close walker does not stall.
  pipe(0, 1, '')
  for (const c of ['rgba8unorm', 'rgba16float']) pipe(1, 1, c)
  for (const n of [1, 4]) for (const c of [format, 'rgba16float']) pipe(2, n, c)
  return {
    upload(frame) {
      const q = frame.folk
      if (q?.count) D.queue.writeBuffer(poses, 0, q.data, 0, q.count * FOLK_FLOATS)
    },
    draw(r, frame, env, sun, kind, samples, colour) {
      const q = frame.folk
      if (!q?.count) return
      r.setPipeline(pipe(kind, kind === 2 ? samples : 1, kind === 0 ? '' : colour))
      r.setBindGroup(0, env)
      r.setBindGroup(1, kind === 0 ? empty : sun)
      r.setBindGroup(2, group)
      r.setVertexBuffer(0, vb)
      r.setIndexBuffer(ib, 'uint16')
      for (const [mesh, first, count] of q.batches) {
        const [start, size, base] = F.meshes[mesh]
        r.drawIndexed(size, count, start, base, first)
      }
    },
  }
}
// WebGL 2: the same poses as uniforms, one draw per person.
function folkGL(gl, assets, program, fragment) {
  const { verts, index, F } = folkBuffers(assets)
  const { id, loc } = program(
    `
uniform vec4 pose[45];
layout(location=0) in vec3 pos;
layout(location=1) in vec4 normalGain;
layout(location=2) in uvec4 tag;
out vec3 world,n,color;
out vec2 card;
flat out float g,mark;
vec3 place(int b,vec4 v){return vec3(dot(pose[b*3],v),dot(pose[b*3+1],v),dot(pose[b*3+2],v));}
void main(){
 int a=int(tag.y&15u),b=int(tag.y>>4);float w=float(tag.z)/255.;
 world=mix(place(a,vec4(pos,1.)),place(b,vec4(pos,1.)),w);
 n=normalize(mix(place(a,vec4(normalGain.xyz,0.)),place(b,vec4(normalGain.xyz,0.)),w));
 int slot=39+int(tag.x/4u);
 uint paint=floatBitsToUint(pose[slot][int(tag.x%4u)]);
 vec3 c=vec3(float(paint&255u),float((paint>>8)&255u),float((paint>>16)&255u))/255.;
 c=min(c*normalGain.w*1.27*(.93+.07*n.y),vec3(1.));
 color=c*c;g=0.;mark=0.;card=vec2(0.);
 vec3 q=world*vec3(1.,mirror,1.)-eye;
 float z=dot(q,forward);
 gl_Position=vec4(dot(q,right)/lens.x,dot(q,up)/lens.y,z-.5,z);
 if(tag.w>0u&&(uint(pose[44].x)&(1u<<tag.w))==0u)gl_Position=vec4(2.,2.,2.,1.);
}`,
    fragment
  )
  const home = gl.getParameter(gl.VERTEX_ARRAY_BINDING),
    vao = gl.createVertexArray()
  gl.bindVertexArray(vao)
  const points = gl.createBuffer()
  gl.bindBuffer(gl.ARRAY_BUFFER, points)
  gl.bufferData(gl.ARRAY_BUFFER, verts, gl.STATIC_DRAW)
  for (const i of [0, 1, 2]) gl.enableVertexAttribArray(i)
  // Core WebGL 2 has no base vertex, so each body moves the attribute origin.
  // That keeps the indices at two bytes each.
  const aim = (base) => {
    gl.vertexAttribPointer(0, 3, gl.FLOAT, false, 20, base * 20)
    gl.vertexAttribPointer(1, 4, gl.BYTE, true, 20, base * 20 + 12)
    gl.vertexAttribIPointer(2, 4, gl.UNSIGNED_BYTE, 20, base * 20 + 16)
  }
  aim(0)
  gl.bindBuffer(gl.ELEMENT_ARRAY_BUFFER, gl.createBuffer())
  gl.bufferData(gl.ELEMENT_ARRAY_BUFFER, index, gl.STATIC_DRAW)
  gl.bindVertexArray(home)
  return {
    id,
    loc,
    draw(frame) {
      const q = frame.folk
      gl.bindVertexArray(vao)
      const before = gl.getParameter(gl.ARRAY_BUFFER_BINDING)
      gl.bindBuffer(gl.ARRAY_BUFFER, points)
      for (const [mesh, first, count] of q.batches) {
        const [start, size, base] = F.meshes[mesh]
        aim(base)
        for (let k = first; k < first + count; k++) {
          gl.uniform4fv(loc.pose, q.data.subarray(k * FOLK_FLOATS, (k + 1) * FOLK_FLOATS))
          gl.drawElements(gl.TRIANGLES, size, gl.UNSIGNED_SHORT, 2 * start)
        }
      }
      gl.bindBuffer(gl.ARRAY_BUFFER, before)
      gl.bindVertexArray(home)
    },
  }
}

// The same C++ camera path drives the native player and this small sample table.
// A hard cut never blends across locations. Only the current shot is interpolated.
const film = { kind: 'city', on: false, paused: false, seconds: 0, at: -1, bank: 0, silent: false },
  duration = reel.frames.length / reel.fps
const stopsBySite = [4, 0, 1, 2, 5, 4, 15, 0, 3, 6, 10, 11, 8, 9, 18, 38, 19, 7, 12, 12, 12, 4, 33, 8]
let score = null,
  ride = -1
const district = [
  'Pest · District V',
  'Buda & Pest',
  'Buda · District I',
  'Buda · District XI',
  'Danube',
  'Pest · District V',
  'Buda & Pest',
  'Buda · District I',
  'Danube',
  'Margitsziget',
  'Buda · District XI',
  'Buda · District XI',
  'Buda · District XI',
  'Pest · District V',
  'Pest · District IX',
  'Buda · District I',
  'Buda · District XI',
  'Buda & Pest',
  'Pest · District IX',
  'Buda · District XI',
  'Pest · District V',
  'Pest · District V',
  'Buda & Pest',
  'Buda & Pest',
  'Buda · District XI',
  'Buda · District XI',
  'Buda · District I',
  'Buda · District I',
  'Pest · District V',
  'Buda',
  'Buda · District XI',
  'Buda · District XI',
  'Buda · District XI',
  'Buda · District XI',
  'Danube',
  'Buda · District I',
  'Buda & Pest',
  'Pest · District V',
  'Buda · District I',
  'Buda · District XI',
  'Pest · District IX',
  'Pest · District IX',
  'Pest',
  'Danube',
]
function region(label) {
  $('region').textContent = label
  $('prev').title = names[(place + names.length - 1) % names.length]
  $('next').title = names[(place + 1) % names.length]
  const n = $('loc'),
    len = n.textContent.length
  n.classList.toggle('long', len > 13)
  n.classList.toggle('wide', len > 23)
}
function labelView(title, area) {
  $('loc').textContent = title
  region(area)
}
function onTrack() {
  icon($('music'), film.silent ? 'mute' : 'sound')
  $('music').setAttribute('aria-label', film.silent ? 'Turn on film score' : 'Mute film score')
  $('music').title = $('music').getAttribute('aria-label') + ' (M)'
}
// Single continuous take from the Buda side. Local x points downriver,
// local z points out from the river façade, and water is at world y=0.
const passageDuration = 15
function riverlightPose(seconds, aspect = 16 / 9) {
  const u = Math.min(1, Math.max(0, seconds / passageDuration))
  const smooth = (x) => x * x * (3 - 2 * x)
  const finish = smooth(Math.max(0, (u - 0.365) / 0.635))
  const glide = 0.36 * u + 0.64 * smooth(u)
  const push = 0.22 * smooth(u) + 0.78 * finish
  const a = -Math.PI / 2 - 0.1114,
    ca = Math.cos(a),
    sa = Math.sin(a)
  const site = (x, h, z) => [175 + ca * x + sa * z, 10.15 + h, -900.5 + ca * z - sa * x]
  const high = Math.max(0, Math.min(1, (1.1 - aspect) / 0.58))
  const eye = site(-19 - 26.5 * glide, 0.48 + 0.34 * glide, 410 - 7 * glide)
  const aim = site(0.8 * (1 - glide), 18.1 + 37.15 * push, 14)
  const fov = 31.6 - 18.25 * push
  const composition = 1.55 + (1.22 - 0.48 * push - 1.55) * high
  const craft = site(
    -66 + 7 * seconds,
    -10.15 + 0.029 * Math.sin(1.36 * seconds + 0.41) + 0.012 * Math.cos(2.54 * seconds),
    300
  )
  return { eye, aim, fov, composition, craft, yaw: -0.1114, clock: 35.7 + seconds }
}

// An inspection camera rides parallel to the hull, without inheriting its roll.
// Each target uses boat metres, a horizontal span and a fixed eye position.
const crossingLenses = {
  deck: ['Upper deck', -2.46, 5.39, -7.96, 4.94, 6.05, 10.85],
  rail: ['Open deck', -3.19, 5.51, 4.65, 4.5, 3.58, -1.04],
  bow: ['Bow', -2.92, 5.61, 10.97, 4.72, 3.61, 4.12],
  cabin: ['Saloon', -2.48, 2.79, 0.31, 5.78, 3.31, 1.6],
  table: ['Window seat', -2.48, 2.81, 0.31, 3.48, 3.51, -0.69],
  broadside: ['Riverboat', -2.08, 4.05, -3.11, 18.6, 4.44, 2.83],
}
function deckView(take, shot) {
  if (!Object.hasOwn(crossingLenses, shot)) return take
  const [, x, y, z, span, h, slip] = crossingLenses[shot]
  const c = Math.cos(take.yaw),
    s = Math.sin(take.yaw)
  const local = (a, b, w) => [take.craft[0] + c * a + s * w, take.craft[1] + b, take.craft[2] + c * w - s * a]
  const eye = local(x - 34, h, z + slip)
  const aim = local(x, y, z)
  const len = Math.hypot(34, h - y, slip)
  const fov = (Math.atan((span * 9) / 32 / len) * 360) / Math.PI
  return { ...take, eye, aim, fov, composition: 1.37 }
}

const tracks = new Map()
function isCrossing() {
  return film.on && film.kind === 'parliament'
}
function syncPlayback() {
  if (!film.on || document.hidden || film.paused) {
    score?.pause()
    return
  }
  const key = 'crossingTrack'
  if (!tracks.has(key)) {
    const clip = new Audio('data/crossing-962b01f908d2d8.m4a')
    clip.loop = true
    tracks.set(key, clip)
  }
  const clip = tracks.get(key)
  if (score !== clip) {
    score?.pause()
    score = clip
  }
  clip.muted = film.silent
  clip.volume = isCrossing() ? 0.93 : 0.84
  clip.currentTime = film.seconds % passageDuration
  clip.play().catch((e) => {
    if (score !== clip || film.paused || !film.on || e.name === 'AbortError') return
    film.silent = true
    clip.muted = true
    onTrack()
    if (e.name === 'NotAllowedError') {
      notice('Tap the speaker for sound')
      clip.play().catch(() => {})
    } else notice('This browser could not play the soundtrack')
  })
}
function playhead(length) {
  $('position').textContent = '0:' + String(Math.floor(film.seconds)).padStart(2, '0')
  $('seek').value = film.seconds
  $('seek').style.setProperty('--progress', (100 * film.seconds) / length + '%')
}
function sampleCrossing() {
  const aspect = city.width / city.height
  const take = deckView(riverlightPose(film.seconds, aspect), film.lens)
  if (film.at !== 0) {
    film.at = place = 0
    $('places').selectedIndex = 0
    $('chapter').textContent = film.lens ? crossingLenses[film.lens][0] : 'Parliament at night'
    labelView('Parliament', 'Danube · Buda bank')
  }
  time = take.clock
  hour = 22.43
  film.bank = 0
  mapCamera = [0, take.eye, take.aim, take.fov, take.composition]
  playhead(passageDuration)
}

function toggleMusic() {
  film.silent = !film.silent
  if (score) score.muted = film.silent
  if (!film.silent && !film.paused && (!score || score.paused)) syncPlayback()
  onTrack()
}
function toggleFilmPause() {
  film.paused = !film.paused
  icon($('hold'), film.paused ? 'play' : 'pause')
  $('hold').setAttribute('aria-label', film.paused ? 'Resume film' : 'Pause film')
  $('hold').title = (film.paused ? 'Resume' : 'Pause') + ' (Space)'
  syncPlayback()
}
function sampleFilm() {
  if (isCrossing()) {
    sampleCrossing()
    return
  }
  const n = clamp(film.seconds * reel.fps, 0, reel.frames.length - 0.0001)
  let k = 0
  while (k + 1 < reel.cues.length && reel.cues[k + 1][0] <= n) k++
  const [first, site, name] = reel.cues[k],
    i = Math.floor(n),
    next = i + 1
  const a = reel.frames[i],
    b = next === reel.cues[k + 1]?.[0] ? a : reel.frames[next % reel.frames.length]
  const p = a.map((v, j) => mix(v, b[j], n - i))
  if (film.at !== k) {
    film.at = k
    place = stopsBySite[site]
    $('places').selectedIndex = place
    $('chapter').textContent = name
    labelView(name, district[place])
  }
  time = p[0]
  hour = p[1]
  film.bank = p[9]
  mapCamera = [0, p.slice(2, 5), p.slice(5, 8), p[8], 1.38]
  $('position').textContent = '0:' + String(Math.floor(film.seconds)).padStart(2, '0')
  $('seek').value = film.seconds
  $('seek').style.setProperty('--progress', (100 * film.seconds) / duration + '%')
}
function runFilm(dt) {
  if (!film.paused) {
    // Only The Crossing matches the length of the looping score.
    const pos =
      isCrossing() && score && !score.paused && score.readyState >= 2 ? score.currentTime : film.seconds + dt
    film.seconds = pos % (isCrossing() ? passageDuration : duration)
  }
  sampleFilm()
}
function startFilm(crossing = !$('pestViews').hidden, autoplay = false) {
  if (photo || film.on) return
  tour(false)
  cycle(false)
  hide(false)
  reset()
  ride = surveyIndex = -1
  $('local').checked = false
  $('weather').value = 'clear'
  wind = [...modes.clear]
  $('season').value = '1'
  season = 1
  $('ramparts').hidden = true
  root.classList.add('filming')
  $('player').hidden = false
  $('pestViews').hidden = true
  const lens = query.get('shot') || location.hash.slice(1).replace(/^parliament-/, '')
  film.lens = crossing && Object.hasOwn(crossingLenses, lens) ? lens : null
  Object.assign(film, {
    on: true,
    kind: crossing ? 'parliament' : 'city',
    paused: true,
    at: -1,
    seconds: 0,
    silent: autoplay,
  })
  score = null
  $('seek').max = (crossing ? passageDuration : duration) - 0.01
  $('player').setAttribute('aria-label', crossing ? 'Parliament at night playback' : 'Blue Hour playback')
  document.querySelector('#now span').textContent = crossing ? 'DANUBE  /  0:15' : 'BLUE HOUR'
  if (!muted) audio.enable(false)
  sampleFilm()
  onTrack()
  toggleFilmPause()
  city.focus({ preventScroll: true })
}
function releaseMotion(returnToView = true) {
  ride = -1
  $('ramparts').hidden = true
  $('pestViews').hidden = true
  for (const b of $$('#tramShortcuts button')) b.setAttribute('aria-pressed', 'false')
  if (!film.on) return
  const crossing = isCrossing()
  film.on = false
  film.paused = false
  film.bank = 0
  lastChange = time
  fpsStart = frames = 0
  syncPlayback()
  if (!muted) audio.enable(true)
  $('player').hidden = true
  root.classList.remove('filming')
  awake()
  if (crossing && returnToView) {
    $('pestViews').hidden = false
    for (const b of $$('#pestViews button')) b.setAttribute('aria-pressed', 'false')
  }
  stampTrack(true)
  hide(false)
  $('grid')
    .querySelectorAll('button')
    .forEach((b) => b.setAttribute('aria-current', 'false'))
}
function toggleFilm() {
  if (film.on) releaseMotion()
  else startFilm()
}
function filmControls() {
  $('movie').onclick = () => startFilm(true)
  $('leave').onclick = () => releaseMotion()
  $('hold').onclick = toggleFilmPause
  $('music').onclick = toggleMusic
  $('seek').oninput = (e) => {
    film.seconds = +e.target.value
    if (score) score.currentTime = film.seconds % passageDuration
    sampleFilm()
  }
  document.addEventListener('visibilitychange', () => {
    if (film.on) syncPlayback()
  })
}
// The moving cameras use the same vehicle transforms as the renderer. Club
// and hill views use the film's camera while city time continues to run.
const excursions = [
  ['Tram 2', 'Pest · Riverside', 4, '23', 7, 15.3, 17.52],
  ['Trams 4 & 6', 'Margaret Bridge', 12, '63', 15, 5.8, 17.65],
  ['Danube cruise', 'On the river', 15, '78', 0, 46, 19.56],
  ['Castle Funicular', 'Buda · District I', 7, '38', -1, 2, 9.57],
  ['A38 roof terrace', 'Buda · District XI', 18, '93', -1, 8.25, 20.8],
  ['Szimpla Kert', 'Pest · District VII', 19, '98', -1, 3, 20.8],
  ['A38 Hajó', 'Buda · District XI', 17, '88', -1, 7, 19.95],
]
let railLine = 1
function rideCamera(a) {
  const [name, area, k, thumb, actor] = excursions[ride]
  const c = reel.frames[Math.floor((reel.cues[k][0] + reel.cues[k + 1][0]) / 2)]
  if (actor < 0) return [0, c.slice(2, 5), c.slice(5, 8), c[8]]
  const onTram = ride === 0 || ride === 1
  const car = onTram ? onRails(railLine, railPosition(railLine, time)) : a[actor]
  const { pos, yaw: y } = car
  const wobble = sin((time - lastChange) * 0.14)
  const local = (x, h, z) => [pos[0] + x * cos(y) + z * sin(y), pos[1] + h, pos[2] + z * cos(y) - x * sin(y)]
  if (onTram) {
    // A wide chase lens over open water would put the camera through
    // apartment walls in Pest. Retract the arm before either abutment.
    const [x, , z] = pos,
      short = ride === 0
    const smooth = (v) => {
      const q = clamp(v, 0, 1)
      return q * q * (3 - 2 * q)
    }
    const quay = smooth((z + 797) / 178) * smooth((690 - z) / 198)
    const margit = z < -1350 ? smooth((346 - Math.abs(x - 4)) / 105) : 0
    const petofi = z > 1880 ? smooth((221 - Math.hypot(x - 1444, z - 2233)) / 92) : 0
    const water = short ? quay : Math.max(margit, petofi)
    const p = meta.services[railLine].path,
      u = railPosition(railLine, time)[3]
    const offset = short ? 22 : 40,
      front = railSample(p, 3, u + offset),
      rear = railSample(p, 3, u - (short ? 12 : 22))
    const after = railSample(p, 3, u + offset + 6),
      before = railSample(p, 3, u + offset - 6)
    const missing = Math.max(0, u + offset - p[p.length - 1][3])
    const dir =
      missing > 0
        ? Math.atan2(front[0] - before[0], front[2] - before[2])
        : Math.atan2(after[0] - before[0], after[2] - before[2])
    // The rail centreline ends under the train midpoint. Hold a cab
    // view through the dwell instead of collapsing onto its roof.
    const end = missing > 0 ? smooth(missing / offset) : 0
    const curve = smooth((Math.abs(sin(dir - car.along)) - 0.055) / 0.57) * (1 - end)
    const lateral = (short ? 6.7 : -8.5) * (1 - 0.66 * curve)
    const grade = Math.max(pos[1], front[1])
    const streetEye = [
      front[0] + lateral * cos(dir) + missing * sin(dir),
      grade + (short ? 4.85 : 7.8) + 6.1 * curve,
      front[2] - lateral * sin(dir) + missing * cos(dir),
    ]
    const streetAim = pos.map((q, i) => mix(q, front[i], 0.32) + 0.065 * (rear[i] - q))
    streetAim[0] += 0.32 * missing * sin(dir)
    streetAim[2] += 0.32 * missing * cos(dir)
    streetAim[1] += 1.84
    const wideEye = short
      ? local(13.9 + 2 * wobble, 3.42, 25.9)
      : local(52, 7.4 + 2 * wobble, 26 + 3 * wobble)
    const wideAim = short ? local(0, 1.8, 3.3) : local(10.3, 1.87, 0)
    const blend = (a, b) => a.map((v, i) => mix(v, b[i], water))
    const fov = mix(37 + curve * 9, short ? 33 : 29, water)
    return [0, blend(streetEye, wideEye), blend(streetAim, wideAim), fov]
  }
  return [0, local(-27 + 4 * wobble, 8, -42), local(0, 4.1, 2), 39]
}
function rideTram(number, stopXY) {
  if (photo) photoMode(false)
  const line = number === 2 ? 1 : number === 4 ? 3 : 5
  railLine = line
  let [t, h] = number === 2 ? [15.3, 16.73] : number === 4 ? [6.4, 16.46] : [6.7, 9.66]
  const r = meta.services[line]
  if (stopXY) {
    let best = Infinity
    for (let i = 0; i < r.stops.length; i++) {
      let p = r.path[r.stops[i]],
        d = Math.hypot(p[0] - stopXY[0], p[2] - stopXY[1])
      if (d < best) {
        best = d
        t = (p[4] - r.epoch + (i === 0 ? 5 : -7) + r.period) % r.period
      }
    }
  }
  setView(number === 2 ? 5 : 8)
  ride = number === 2 ? 0 : 1
  time = lastChange = t
  setHour(h)
  $('weather').value = 'clear'
  labelView('Tram ' + number, ['', 'Jászai Mari tér', '', 'Újbuda-központ', '', 'Széll Kálmán tér'][line])
  mapCamera = rideCamera(poses(time))
  $('grid')
    .querySelectorAll('button')
    .forEach((b) => b.setAttribute('aria-current', 'false'))
  for (const b of $$('#tramShortcuts button'))
    b.setAttribute('aria-pressed', String(+b.dataset.ride === number))
  hide(false)
  awake()
}
function excursion(i) {
  if (i === 0 || i === 1) {
    rideTram(i === 0 ? 2 : 4)
    return
  }
  const [name, area, k, thumb, actor, t, h] = excursions[i]
  setView(stopsBySite[reel.cues[k][1]])
  ride = i
  time = lastChange = t
  setHour(h)
  $('weather').value = 'clear'
  labelView(name, area)
  mapCamera = rideCamera(poses(time))
  $('grid')
    .querySelectorAll('button')
    .forEach((b) => b.setAttribute('aria-current', 'false'))
}
const rampartViews = {
  river: [[146, 17, 55], [6, 8, -4], 46, 8.63],
  north: [[73, 21, -161], [9, 8.5, -43], 37.5, 8.24],
  south: [[64, 16, 143], [7, 6.5, 32], 35.5, 9.85],
  court: [[-55, 12, 89], [1, 4, 18], 43, 15.52],
  steps: [[58, -9, 1], [9, 4, 1], 42, 8.79],
}
function rampartAngle(key, light = true) {
  if (!Object.hasOwn(rampartViews, key)) key = 'river'
  const [eye, aim, fov, h] = rampartViews[key]
  const hill = ([x, y, z]) => [
    -697 + (x + 65) * cos(0.44) + (z - 4) * sin(0.44),
    59 + y,
    -337.79 + (z - 4) * cos(0.44) - (x + 65) * sin(0.44),
  ]
  reset()
  mapCamera = [18, hill(eye), hill(aim), fov]
  if (light) setHour(h)
  for (const b of $$('#ramparts button')) b.setAttribute('aria-pressed', String(key === b.dataset.angle))
}
function normalize(s) {
  return s
    .normalize('NFD')
    .replace(/[\u0300-\u036f]/g, '')
    .toLowerCase()
    .trim()
}
function makeCard(grid, title, thumb, group, select, keywords = '') {
  const b = document.createElement('button'),
    pic = new Image()
  pic.alt = ''
  pic.loading = 'lazy'
  pic.decoding = 'async'
  pic.dataset.url = thumb
  b.dataset.tags = normalize(title + ' ' + keywords)
  b.dataset.group = group
  const caption = document.createElement('span')
  caption.textContent = title
  b.append(pic, caption)
  b.onclick = () => {
    $('views').close()
    select()
  }
  $(grid).appendChild(b)
  return b
}
function gallery() {
  const tags = [
    'Országház Kossuth',
    'Széchenyi Lánchíd',
    'Budavári Palota',
    'Gellérthegy',
    '',
    '',
    'Szabadság híd',
    'Halászbástya',
    'Margit híd',
    'Margitsziget',
    'University',
    'University',
    'club nightlife',
    'Bazilika',
    'University',
  ]
  names.forEach((title, i) => {
    $('places').add(new Option(title, i))
    const b = makeCard(
      'grid',
      title,
      thumbs[i],
      i >= 20 ? 2 : 1,
      () => {
        setView(i)
        if (i >= 20) setHour(scenes[i][4])
        else if (i === 12) setHour(19.95)
      },
      tags[i] || ''
    )
    if (i < 4) b.style.order = -2
  })
  excursions.forEach(([name, area, k, key], i) => {
    const b = makeCard(
      'rides',
      name,
      cards['cue-' + key],
      i < 4 ? 3 : 4,
      () => {
        if (i === 1 && /\b6\b/.test($('search').value)) rideTram(6)
        else excursion(i)
      },
      area + (i < 4 ? ' ride' : ' nightlife club') + (i < 2 ? ' villamos tram' + (i ? ' 4 6' : ' 2') : '')
    )
    b.dataset.badge = i < 4 ? 'Ride' : 'Nightlife'
    b.style.order = -1
  })
  surveys.forEach((q, i) =>
    makeCard(
      'surveyGrid',
      q.name,
      cards['geo-' + q.id],
      i >= 9 ? 5 : 1,
      () => visitSurvey(i),
      i >= 9 ? 'aerial' : ''
    )
  )
  const tabs = [...$$('#tabs button')],
    buttons = [...$$('#shelf button')]
  let group = 0
  function filter() {
    let n = 0
    const term = normalize($('search').value)
    for (const b of buttons) {
      b.hidden = !!(
        (group && +b.dataset.group !== group) ||
        !term.split(/\s+/).every((t) => b.dataset.tags.includes(t))
      )
      if (b.hidden) continue
      n++
      const img = b.firstElementChild
      if (!img.hasAttribute('src')) img.src = img.dataset.url
    }
    $('total').textContent = n + ' ' + (n === 1 ? 'view' : 'views')
    $('noMatches').hidden = !!n
    $('shelf').scrollTop = 0
    tabs.forEach((b, i) => b.setAttribute('aria-pressed', String(group === i)))
  }
  tabs.forEach(
    (b, i) =>
      (b.onclick = () => {
        group = i
        filter()
      })
  )
  $('search').oninput = filter
  $('search').addEventListener('keydown', (e) => {
    if (e.key !== 'Enter') return
    const visible = buttons.filter((b) => !b.hidden)
    if (visible.length === 1) visible[0].click()
    else $('search').blur()
  })
  function open() {
    group = 0
    $('search').value = ''
    $('tabs').scrollLeft = 0
    filter()
    $('views').showModal()
    $('shelf').scrollTop = 0
  }
  $('place').onclick = $('browse').onclick = open
}

// The river view is a measured composition. Dragging or zooming keeps
// the same point of interest. Roll eases off as the camera moves away.
const pestStudy = {
  eye: [-32, 0.2, 409],
  aim: [0.2, 24.5, 14],
  fov: 30.2,
  roll: 0.016,
  clock: 35.7,
  hour: 22.43,
}
const pestAngles = {
  wide: {
    label: 'River',
  },
  arcade: {
    fov: 5.9,
    aim: [0, 17.45, 52],
    eye: [4, 1, 409],
    roll: 0,
    label: 'Arcade',
  },
  column: {
    fov: 2.45,
    aim: [3, 13.8, 52],
    eye: [-24, 1, 409],
    roll: 0,
    label: 'Stone',
  },
  wing: {
    fov: 5.3,
    aim: [-63, 17, 38],
    eye: [-32, 1, 409],
    roll: 0,
    label: 'Wing',
  },
  dome: {
    fov: 12.1,
    aim: [0, 57, 14],
    eye: [4, 1, 409],
    roll: 0,
    label: 'Dome',
  },
  lantern: {
    fov: 6.5,
    aim: [0, 64.5, 14],
    eye: [4, 1, 409],
    roll: 0,
    label: 'Crown',
  },
  spire: {
    fov: 4.68,
    aim: [22.55, 44, 49],
    roll: 0,
    label: 'Spire',
  },
  raking: {
    fov: 7.1,
    aim: [0, 27, 52],
    eye: [278, 43, 230],
    roll: 0,
    label: 'South',
  },
}
function showParliamentNight(key = 'wide') {
  const a = -pi / 2 - 0.1114
  const site = ([x, y, z]) => [175 + cos(a) * x + sin(a) * z, 10.15 + y, -900.5 + cos(a) * z - sin(a) * x]
  if (!Object.hasOwn(pestAngles, key)) key = 'wide'
  const lens = { ...pestStudy, ...pestAngles[key] }
  tour(false)
  scene(0)
  mapCamera = [0, site(lens.eye), site(lens.aim), lens.fov, 1.63, lens.roll]
  time = lastChange = lens.clock
  setHour(lens.hour)
  $('weather').value = 'clear'
  wind = [...modes.clear]
  labelView('Parliament', key === 'wide' ? 'Danube · Buda bank' : 'River front · ' + lens.label)
  $('pestViews').hidden = false
  for (const b of $$('#pestViews button')) b.setAttribute('aria-pressed', String(b.dataset.lens === key))
}
let noteTimer = 0,
  oldStamp = '',
  poseTime = 0,
  photoUrl,
  photoFile,
  lastTick = 0,
  due = 0,
  hidden = false
const reduced = window.matchMedia('(prefers-reduced-motion: reduce)').matches
const welcome = 19.78
function notice(msg) {
  const n = $('toast')
  n.textContent = msg
  n.style.opacity = 1
  clearTimeout(noteTimer)
  noteTimer = setTimeout(() => (n.style.opacity = 0), 2050)
}
let panel = null,
  automatic = false
function hide(v, fromIdle = false) {
  if (photo) return
  if (v) collapse()
  hidden = v
  automatic = v && fromIdle
  root.classList.toggle('hidden', v)
  $('controls').inert = v
}
function awake() {
  clearTimeout(idleID)
  if (!$('idle').checked || hidden || panel || photo || film.on) return
  idleID = setTimeout(() => {
    if (!document.querySelector('dialog[open], #controls :focus-visible') && !photo && !film.on && !panel)
      hide(true, true)
  }, 5600)
}
function collapse(focus = false) {
  if (!panel) return
  const target = panel
  panel = null
  $(target.getAttribute('aria-controls')).hidden = true
  target.setAttribute('aria-expanded', 'false')
  if (focus) target.focus({ preventScroll: true })
  awake()
}
function bindTools() {
  const toggles = [$('menuToggle'), $('timeToggle')]
  for (const btn of toggles)
    btn.onclick = () => {
      const old = panel
      collapse()
      if (old === btn) return
      panel = btn
      clearTimeout(idleID)
      const sheet = $(btn.getAttribute('aria-controls'))
      btn.setAttribute('aria-expanded', 'true')
      sheet.hidden = false
      sheet.scrollTop = 0
      if (sheet.id === 'bar') stampTrack(true)
    }
  const elsewhere = (el) =>
    panel && !panel.contains(el) && !$(panel.getAttribute('aria-controls')).contains(el)
  document.addEventListener(
    'pointerdown',
    (e) => {
      if (!elsewhere(e.target)) return
      collapse()
      // One tap dismisses a sheet. It must not also switch off the interface.
      if (e.target === city) e.stopPropagation()
    },
    true
  )
  document.addEventListener('focusin', (e) => {
    if (elsewhere(e.target)) collapse()
  })
  document.addEventListener(
    'keydown',
    (e) => {
      if ((automatic && e.key.toLowerCase() !== 'h') || (e.key === 'Tab' && hidden)) hide(false)
      if (e.key === 'Escape' && panel) {
        collapse(true)
        e.preventDefault()
        e.stopPropagation()
        return
      }
      if (
        panel &&
        !['Tab', 'Enter', ' ', 'Shift', 'Control', 'Alt', 'Meta'].includes(e.key) &&
        e.target.tagName !== 'INPUT'
      )
        collapse()
      awake()
    },
    true
  )
  $('drawer').addEventListener(
    'click',
    (e) => {
      const b = e.target.closest('button')
      if (b && !['audio', 'full'].includes(b.id)) collapse(true)
    },
    true
  )
  for (const d of $$('dialog')) d.addEventListener('close', awake)
  $('placeCount').textContent = names.length + surveys.length + excursions.length
  $('full').hidden = !(document.fullscreenEnabled || document.webkitFullscreenEnabled)
  window.addEventListener('pointerdown', awake, { passive: true })
  window.addEventListener(
    'pointermove',
    (e) => {
      if (automatic && e.pointerType === 'mouse' && !e.buttons) hide(false)
      awake()
    },
    { passive: true }
  )
}
function reset() {
  yaw = elev = tilt = az = 0
  magnify = zoom = 1
}
function scene(n, trans = false) {
  releaseMotion(false)
  mapCamera = null
  surveyIndex = -1
  place = (n + names.length) % names.length
  lastChange = time
  reset()
  labelView(names[place], district[place])
  $('places').selectedIndex = place
  $('grid')
    .querySelectorAll('button')
    .forEach((el, i) => el.setAttribute('aria-current', String(i === place)))
  if (place === 7) {
    $('ramparts').hidden = false
    rampartAngle('river', false)
  }
  if (trans && !reduced) {
    $('veil').animate([{ opacity: 0.45 }, { opacity: 0 }], { duration: 640 })
  }
}
function cycle(on) {
  playing = on
  icon($('play'), on ? 'pause' : 'play')
  $('play').title = (on ? 'Pause' : 'Play') + ' day cycle'
  $('play').setAttribute('aria-label', $('play').title)
  if (on) $('local').checked = false
}
function tour(on) {
  if (on && film.on) releaseMotion()
  if (on && (ride >= 0 || mapCamera)) scene(place)
  if (!on && touring && $('toast').textContent.startsWith('Tour ·')) $('toast').style.opacity = 0
  touring = on
  $('tour').setAttribute('aria-pressed', String(on))
  $('auto').checked = on
  poseTime = time
  if (on) {
    notice('Tour · ' + names[place])
    lastChange = time
  }
}
function stampTrack(force = false) {
  const stampNow = stamp(hour)
  if (!force && oldStamp === stampNow) return
  const c = $('scale'),
    box = c.getBoundingClientRect()
  oldStamp = stampNow
  $('clock').textContent = stampNow
  $('hour').value = Math.floor(hour * 60)
  $('hour').setAttribute('aria-valuetext', stampNow)
  if (box.width < 1) return
  const scale = 2,
    w = (c.width = Math.round(box.width * scale)),
    h = (c.height = Math.round(box.height * scale)),
    g = c.getContext('2d')
  const left = 14,
    right = w - 14,
    x = mix(left, right, hour / 24)
  const ramp = g.createLinearGradient(left, 0, right, 0)
  ;[
    [0, '#a0b5e1'],
    [0.2, '#d3a4c8'],
    [0.28, '#ffbf84'],
    [0.5, '#ffefcf'],
    [0.72, '#ffbe81'],
    [0.81, '#dfa0ae'],
    [1, '#a0b5e1'],
  ].forEach((a) => ramp.addColorStop(...a))
  g.fillStyle = ramp
  const ticks = w < 305 ? 48 : 96
  for (let j = 0; j <= ticks; j++) {
    const b = left + ((right - left) * j) / ticks,
      whole = j % (ticks / 24) === 0,
      l = j % (ticks / 4) === 0 ? 29 : whole ? 19 : 10
    g.globalAlpha = whole ? 0.97 : 0.62
    g.fillRect(Math.round(b) - 1, h - l - 5, 2, l)
  }
  g.globalAlpha = 1
  g.shadowColor = '#07132088'
  g.shadowBlur = 7
  g.fillStyle = '#ffe3b2'
  g.fillRect(x - 2, h - 39, 4, 36)
  g.beginPath()
  g.arc(x, h - 38, 7.5, 0, pi * 2)
  g.fill()
}
function setHour(h) {
  $('local').checked = false
  cycle(false)
  hour = h % 24
  stampTrack()
}
function setView(n) {
  tour(false)
  scene(n, true)
}
function closeView(back = false) {
  const total = names.length - 20
  const n = place < 20 ? (back ? names.length - 1 : 20) : 20 + ((place - 20 + (back ? total - 1 : 1)) % total)
  setView(n)
  setHour(scenes[n][4])
  $('weather').value = 'clear'
}
function photoMode(on) {
  collapse()
  hide(false)
  photo = on
  $('controls').inert = on
  root.classList.toggle('photo', on)
  $('photoBar').hidden = !on
  if (on) {
    if (film.on) releaseMotion()
    tour(false)
    cycle(false)
    $('local').checked = false
  } else awake()
}
async function sounds() {
  try {
    muted = !muted
    await audio.enable(!muted)
    $('audio').setAttribute('aria-pressed', String(!muted))
  } catch {
    muted = true
    notice('The browser blocked sound. Tap to try again.')
  }
}
function resize() {
  resolution()
  stampTrack(true)
}
function visitSurvey(index) {
  const i = (index + surveys.length) % surveys.length
  const q = surveys[i]
  tour(false)
  scene(q.scene)
  surveyIndex = i
  mapCamera = [0, q.eye, q.aim, q.fov, q.aspect]
  $('drift').checked = false
  labelView(q.name, i >= 9 ? 'Aerial view' : district[q.scene])
  $('weather').value = 'clear'
  setHour(q.hour)
  time = lastChange = q.time
}
function trackPhoneViewport() {
  const view = window.visualViewport
  const sync = () => {
    const available = view?.height || innerHeight
    const keyboard =
      !!document.querySelector('dialog[open] input[type=search]:focus') && available < innerHeight * 0.84
    root.classList.toggle('keyboard', keyboard)
    root.style.setProperty('--vh', Math.round(available) + 'px')
    root.style.setProperty('--vo', Math.round(view?.offsetTop || 0) + 'px')
  }
  sync()
  view?.addEventListener('resize', sync)
  view?.addEventListener('scroll', sync)
  window.addEventListener('orientationchange', () => setTimeout(sync, 240))
  document.addEventListener('focusout', () => requestAnimationFrame(sync))
  document.addEventListener('focusin', sync)
  const active = () => {
    activeUntil = performance.now() + 900
  }
  window.addEventListener('pointerdown', active, { passive: true })
  window.addEventListener(
    'pointermove',
    (e) => {
      if (e.buttons) active()
    },
    { passive: true }
  )
  $('expand').hidden = !(document.fullscreenEnabled || document.webkitFullscreenEnabled)
  $('expand').onclick = () => {
    $('prefs').close()
    $('full').click()
  }
  $('quality').options[0].text = 'Adaptive'
}
function configure() {
  if (!document.documentElement.hasAttribute('data-inline')) {
    const toggle = $('meshSwitch')
    toggle.hidden = false
    toggle.textContent = compactCity ? 'Reload in full detail · ~67 MB' : 'Reload in light mode · ~19 MB'
    toggle.onclick = () => {
      const url = new URL(location.href)
      if (compactCity) url.searchParams.set('mesh', 'full')
      else url.searchParams.delete('mesh')
      location.replace(url.href)
    }
  }
  if (handset) {
    trackPhoneViewport()
    city.setAttribute(
      'aria-label',
      'Budapest in 3D. Drag to orbit, pinch or double tap to zoom, tap once to hide or show controls.'
    )
  }
  gallery()
  filmControls()
  bindTools()
  if (reduced) $('drift').checked = false
  $('brand').onclick = () => {
    setView(0)
    setHour(welcome)
    $('weather').value = 'clear'
    $('season').value = 1
  }
  for (const [index, [name, h, w]] of stops.entries()) {
    const b = document.createElement('button')
    b.innerHTML = name + '<span>' + stamp(h) + '</span>'
    b.dataset.index = index
    b.onclick = () => {
      if (index === 8 && place === 0 && ride < 0 && !film.on && !photo) {
        showParliamentNight()
        setHour(h)
      } else {
        setHour(h)
        $('weather').value = w
      }
      $('prefs').close()
    }
    $('moments').appendChild(b)
  }
  $('hour').oninput = (e) => setHour(+e.target.value / 60)
  $('speed').onclick = () => {
    speed = speed >= 8 ? 0.5 : speed * 2
    $('speed').textContent = speed + '×'
  }
  $('play').onclick = () => {
    if ($('local').checked) {
      $('local').checked = false
      cycle(false)
    } else cycle(!playing)
  }
  $('prev').onclick = () => setView(place - 1)
  $('next').onclick = () => setView(place + 1)

  $('places').onchange = () => {
    setView($('places').selectedIndex)
    $('prefs').close()
  }
  $('auto').onchange = () => tour($('auto').checked)
  $('tour').onclick = () => tour(!touring)
  $('audio').onclick = sounds
  $('local').onchange = () => {
    if ($('local').checked) {
      cycle(false)
      syncClock()
    }
  }
  $('quality').onchange = () => {
    mode = $('quality').value
    due = 0
    scaleFactor = 1
    resize()
  }
  $('idle').onchange = awake
  $('settings').onclick = () => {
    for (const b of $('moments').children) {
      if (!b.style.backgroundImage)
        b.style.backgroundImage =
          'linear-gradient(#06112336,#061123b8),url(' + lightThumbs[b.dataset.index] + ')'
    }
    $('prefs').showModal()
    $('prefs').scrollTop = 0
  }
  $$('dialog').forEach((m) =>
    m.addEventListener('click', (e) => {
      if (e.target === m) {
        const r = m.getBoundingClientRect()
        if (e.clientX < r.left || e.clientX > r.right || e.clientY < r.top || e.clientY > r.bottom) m.close()
      }
    })
  )
  $$('.close').forEach((b) => (b.onclick = () => b.closest('dialog').close()))
  $('full').onclick = async () => {
    try {
      if (document.fullscreenElement) await document.exitFullscreen()
      else if (document.webkitFullscreenElement) document.webkitExitFullscreen()
      else if (document.documentElement.requestFullscreen) await document.documentElement.requestFullscreen()
      else if (document.documentElement.webkitRequestFullscreen)
        document.documentElement.webkitRequestFullscreen()
      else notice('Open in a full-screen browser for a larger view')
    } catch {
      notice('Full screen is unavailable here')
    }
  }
  document.onfullscreenchange = document.onwebkitfullscreenchange = () => {
    const on = !!(document.fullscreenElement || document.webkitFullscreenElement)
    $('full').textContent = on ? 'Leave full screen' : 'Full screen'
    $('expand').textContent = on ? 'Leave full screen' : 'Full screen'
  }
  $('photo').onclick = () => photoMode(true)
  $('cancelPhoto').onclick = () => photoMode(false)
  $('shutter').onclick = () => (snapshot = true)
  $('reset').onclick = reset
  $('done').onclick = () => $('result').close()
  $('share').onclick = async () => {
    try {
      await navigator.share({ title: 'Duna · ' + $('loc').textContent, files: [photoFile] })
    } catch (e) {
      if (e.name !== 'AbortError') $('size').textContent = 'Try Save PNG'
    }
  }
  $('result').onclose = () => {
    URL.revokeObjectURL(photoUrl)
    photoUrl = null
    photoFile = null
  }
  const hands = new Map()
  let mark = null,
    separation = 0,
    tapTimer = 0,
    priorTap = null
  const clearTap = () => {
    clearTimeout(tapTimer)
    tapTimer = 0
    priorTap = null
  }
  document.addEventListener(
    'pointerdown',
    (e) => {
      if (e.target !== city) clearTap()
    },
    { capture: true }
  )
  function tap(e) {
    if (!handset || e.pointerType !== 'touch' || film.on) {
      if (!photo) hide(!hidden)
      return
    }
    if (priorTap && Math.hypot(priorTap[0] - e.clientX, priorTap[1] - e.clientY) < 40) {
      clearTap()
      if (touring) tour(false)
      magnify = magnify < 0.82 ? 1 : 0.59
      return
    }
    clearTap()
    priorTap = [e.clientX, e.clientY]
    tapTimer = setTimeout(() => {
      clearTap()
      if (!photo) hide(!hidden)
    }, 245)
  }
  const gap = () => {
    const a = [...hands.values()]
    return Math.hypot(a[0][0] - a[1][0], a[0][1] - a[1][1])
  }
  city.onpointerdown = (e) => {
    if (e.button !== 0) return
    city.setPointerCapture(e.pointerId)
    hands.set(e.pointerId, [e.clientX, e.clientY])
    if (hands.size === 1) mark = [e.clientX, e.clientY, performance.now()]
    else {
      clearTap()
      mark = null
      separation = gap()
    }
  }
  city.onpointermove = (e) => {
    let a = hands.get(e.pointerId)
    if (!a) return
    const dx = e.clientX - a[0],
      dy = e.clientY - a[1]
    hands.set(e.pointerId, [e.clientX, e.clientY])
    if (hands.size > 1) {
      if (film.on) releaseMotion()
      if (touring) tour(false)
      const sep = gap()
      if (separation > 6 && sep > 6) zoom = magnify = clamp((magnify * separation) / sep, 0.41, 2.25)
      separation = sep
      return
    }
    if (mark && Math.hypot(mark[0] - e.clientX, mark[1] - e.clientY) < (e.pointerType === 'touch' ? 8 : 4))
      return
    clearTap()
    mark = null
    if (film.on) releaseMotion()
    if (touring) tour(false)
    yaw = clamp(yaw - (dx * 2.12) / innerWidth, -1.51, 1.51)
    elev = clamp(elev + (dy * 1.25) / innerHeight, -0.48, 1.01)
    az = yaw
    tilt = elev
  }
  city.onpointerup = (e) => {
    hands.delete(e.pointerId)
    if (mark && performance.now() - mark[2] < 440) tap(e)
    mark = null
  }
  window.addEventListener('blur', () => {
    clearTap()
    hands.clear()
    mark = null
  })
  city.onpointercancel = city.onlostpointercapture = (e) => {
    if (hands.delete(e.pointerId)) {
      clearTap()
      mark = null
    }
  }
  city.addEventListener(
    'wheel',
    (e) => {
      e.preventDefault()
      if (film.on) releaseMotion()
      magnify = clamp(magnify * Math.exp(0.00155 * e.deltaY), 0.41, 2.25)
      zoom = mix(zoom, magnify, 0.72)
    },
    { passive: false }
  )
  window.addEventListener('keydown', (e) => {
    if (document.querySelector('dialog[open]') || e.ctrlKey || e.metaKey || e.altKey) return
    if (e.target.tagName === 'INPUT' && e.key.startsWith('Arrow')) return
    if ((e.key === 'Enter' || e.key === ' ') && ['BUTTON', 'A', 'INPUT'].includes(e.target.tagName)) return
    if (film.on) {
      const command = {
        j: releaseMotion,
        escape: releaseMotion,
        ' ': toggleFilmPause,
        m: toggleMusic,
        h: () => hide(!hidden),
        f: () => $('full').click(),
      }[e.key.toLowerCase()]
      if (command) {
        e.preventDefault()
        command()
        return
      }
      if (e.key.startsWith('Arrow') || ['c', 'u', 'k', 't'].includes(e.key.toLowerCase())) releaseMotion()
      else return
    }
    if (!photo && e.key.toLowerCase() === 'n') {
      e.preventDefault()
      showParliamentNight()
      return
    }
    if (!photo && ['2', '4', '6'].includes(e.key)) {
      e.preventDefault()
      rideTram(+e.key)
      return
    }
    if (e.key === 'Escape') {
      if (photo) photoMode(false)
      else if (ride >= 0) setView(place)
      else {
        hide(false)
        tour(false)
        reset()
      }
      return
    }
    if (e.key === 'Enter' && !photo) return
    const cmd = {
      j: toggleFilm,
      u: () =>
        visitSurvey(
          surveyIndex < 0 ? (e.shiftKey ? surveys.length - 1 : 0) : surveyIndex + (e.shiftKey ? -1 : 1)
        ),
      k: () => closeView(e.shiftKey),
      arrowleft: () => setView(place - 1),
      arrowright: () => setView(place + 1),
      ' ': () => cycle(!playing),
      m: sounds,
      t: () => tour(!touring),
      h: () => hide(!hidden),
      r: () => {
        $('weather').value = $('weather').value === 'clear' ? 'drizzle' : 'clear'
      },
      c: () => photoMode(!photo),
      enter: () => {
        if (photo) snapshot = true
      },
      f: () => $('full').click(),
    }[e.key.toLowerCase()]
    if (cmd) {
      e.preventDefault()
      cmd()
    }
  })
  window.addEventListener('resize', resize)
  window.addEventListener('orientationchange', resize)
  for (const b of $$('#tramShortcuts button')) b.onclick = () => rideTram(+b.dataset.ride)
  for (const b of $$('#pestViews button')) b.onclick = () => showParliamentNight(b.dataset.lens)
  for (const b of $$('#ramparts button'))
    b.onclick = () => {
      tour(false)
      rampartAngle(b.dataset.angle)
    }
  scene(place)
  if (query.has('night') || location.hash === '#parliament-night') showParliamentNight(query.get('night'))
  if (query.has('bastion')) {
    scene(7)
    rampartAngle(query.get('bastion'))
  }
  const requested = Number(query.get('tram'))
  if ([2, 4, 6].includes(requested)) rideTram(requested)
  if (requested === 2 && query.has('leg') && Number.isFinite(+query.get('leg'))) {
    const run = meta.services[railLine]
    const start = run.path[run.stops[7]][4],
      end = run.path[run.stops[8] + 1][4]
    time = lastChange =
      (start + clamp(+query.get('leg'), 0, end - start) - run.epoch + run.period) % run.period
    mapCamera = rideCamera(poses(time))
  }

  if ((query.has('bastion') || query.has('tram')) && query.has('hour'))
    setHour(clamp(+query.get('hour') || 0, 0, 23.99))
  const inspect = surveys.findIndex((q) => q.id === query.get('survey'))
  if (inspect >= 0) visitSurvey(inspect)
  resize()
  awake()
}
function capture() {
  const tmp = document.createElement('canvas')
  tmp.width = city.width
  tmp.height = city.height
  const c = tmp.getContext('2d')
  c.drawImage(city, 0, 0)
  c.drawImage(skyFX, 0, 0)
  c.shadowColor = '#000'
  c.shadowBlur = 5
  c.fillStyle = '#fff'
  const w = tmp.width
  c.font = Math.max(w / 132, 11) + 'px system-ui'
  c.fillText('© OpenStreetMap contributors   ·   Mapzen   ·   EU-DEM', w * 0.022, tmp.height - w * 0.019)
  tmp.toBlob((b) => {
    if (!b) {
      notice('Photo unavailable')
      return
    }
    photoUrl = URL.createObjectURL(b)
    photoFile = new File(
      [b],
      'Duna-' + $('loc').textContent.replaceAll(' ', '-') + '-' + stamp(hour).replace(':', '') + '.png',
      { type: 'image/png' }
    )
    $('shot').src = $('save').href = photoUrl
    $('save').download = photoFile.name
    $('share').hidden = !navigator.canShare?.({ files: [photoFile] })
    $('size').textContent = tmp.width + ' × ' + tmp.height
    $('result').showModal()
  })
}
const clockFormatter = new Intl.DateTimeFormat('en-GB', {
  timeZone: 'Europe/Budapest',
  hourCycle: 'h23',
  hour: '2-digit',
  minute: '2-digit',
  second: '2-digit',
})
function syncClock() {
  const a = clockFormatter.format(new Date()).split(':').map(Number)
  hour = (a[0] + a[1] / 60 + a[2] / 3600) % 24
}
function tick(now) {
  if (!renderer) return
  requestAnimationFrame(tick)
  if (document.hidden || $('result').open || $('atlas').open || $('views').open) return
  // On phones, spend the extra frames on direct manipulation. The clock,
  // moving vehicles and the movie still run at their original wall speed.
  const relaxed = handset && now >= activeUntil
  const target = { balanced: relaxed ? 30 : 60, cinema: 30, ultra: 60, eco: 24 }[mode]
  if (
    film.on &&
    film.paused &&
    film.lastPaused === film.seconds &&
    city.width === film.w &&
    city.height === film.h
  )
    return
  if (film.on) {
    film.lastPaused = film.paused ? film.seconds : -1
    film.w = city.width
    film.h = city.height
  }
  if (now + 0.9 < due && !snapshot && !film.paused) return
  // Carry fractional refresh periods, e.g. alternate two and three display
  // intervals at 24 fps on a 60 Hz panel. Discard any backlog after a pause.
  const period = 1000 / target
  due = (now - due >= period || !due ? now : due) + period
  if (now - lastTick > 475) {
    frames = fpsStart = 0
  }
  const dt = lastTick ? clamp((now - lastTick) / 1000, 0.001, 0.14) : 0.016
  lastTick = now
  if (film.on) runFilm(dt)
  else time += dt
  if ($('local').checked) syncClock()
  else if (playing) hour = (hour + speed * dt * 0.21) % 24
  if (touring && time - poseTime >= 9) {
    poseTime = time
    scene(place + 1, true)
  }
  const which = +$('season').value
  if (which < 0) season = 1.5 - 1.5 * cos((time * pi) / 32)
  else season = mix(season, which, 1 - Math.exp(-dt * 3.6))
  if (snapshot) resolution(true)
  const f = frame(dt)
  renderer.draw(f)
  particles(f)
  if (!film.on && !muted) audio.update(f)
  if (snapshot) {
    capture()
    snapshot = false
    resolution()
  }
  if (!film.on) stampTrack()
  root.classList.toggle('day', f.sun[1] > -0.066 && f.cloud < 0.72)
  if (!fpsStart) fpsStart = now
  ++frames
  if (now - fpsStart >= 1100) {
    const fpsWindow = fpsStart
    viewFPS = Math.round((frames * 1000) / (now - fpsStart))
    frames = 0
    fpsStart = now
    $('engine').textContent =
      renderer.name + '   ·   ' + viewFPS + ' fps   ·   ' + city.width + ' × ' + city.height
    if (mode === 'balanced' && now - lastResize > 3200 && time > 3 && now - fpsWindow < 1450) {
      let v = scaleFactor
      if (viewFPS < (handset ? 24 : 43) && v > 0.72) v -= 0.1
      else if (viewFPS > (handset ? 28 : 53) && v < 0.98) v += 0.065
      if (v !== scaleFactor) {
        scaleFactor = clamp(v, 0.7, 1)
        lastResize = now
        resize()
      }
    }
  }
}

const compactTextures = compactCity
  ? {
      map0: 'stream/compact-map0-c91fea297e34e7a1.jpg',
      map1: 'stream/compact-map1-255b834d73bdb069.jpg',
      map2: 'stream/compact-map2-836342ea76c1e7e4.jpg',
      map3: 'stream/compact-map3-8beeadd619d09314.jpg',
      map4: 'stream/compact-map4-29d35b366bddf27e.jpg',
      map5: 'stream/compact-map5-2b5294391671942c.jpg',
      map6: 'stream/compact-map6-2c2c910b207616e1.jpg',
      map7: 'stream/compact-map7-8ac15c8a687c26c6.jpg',
      map8: 'stream/compact-map8-e089a363d360643a.jpg',
      map9: 'stream/compact-map9-33570411266d5fa7.jpg',
      map10: 'stream/compact-map10-d8bba6e008c79b2d.jpg',
      map11: 'stream/compact-map11-209476c0f7a2ee10.jpg',
      map12: 'stream/compact-map12-d44531652d8c1567.jpg',
      map13: 'stream/compact-map13-ac8cf1f77eebde8f.jpg',
      map14: 'stream/compact-map14-d8483d9453785755.jpg',
      map15: 'stream/compact-map15-c2b89469a14725c8.jpg',
      map16: 'stream/compact-map16-1f51962e04115061.jpg',
      map17: 'stream/compact-map17-a25577b910011b51.jpg',
      map18: 'stream/compact-map18-b74d268681c9845b.jpg',
      map19: 'stream/compact-map19-e8789947d8b1d5dd.jpg',
      map20: 'stream/compact-map20-d4abc5f2d4f7c05c.jpg',
      map21: 'stream/compact-map21-3b72b15bc88da5cc.jpg',
      map22: 'stream/compact-map22-3ccc6668a1c58e03.jpg',
      map23: 'stream/compact-map23-09ea4b295cdd396c.jpg',

      day: 'stream/compact-day-a0908b26e6175adb.bin',
      leaves: 'stream/compact-leaves-50b1315e6f6e3ee1.bin',
      roads: 'stream/compact-roads-cfbfbc82d82a5459.bin',
    }
  : null
function hosted(name) {
  return compactTextures?.[name] ?? assetsURL?.[name]
}
let receivedBytes = 0,
  lastReport = 0
async function fetchScene(path, options) {
  const response = await fetch(path, options)
  if (!response.ok || !response.body || root.dataset.driver || !window.TransformStream) return response
  // Mesh parts can take minutes on a slow connection. Show actual bytes arriving
  // between decode steps without buffering a second copy of the response.
  const body = response.body.pipeThrough(
    new TransformStream({
      transform(chunk, controller) {
        receivedBytes += chunk.byteLength
        const now = performance.now()
        if (now - lastReport > 700 && !document.querySelector('progress').hidden) {
          lastReport = now
          if (parent !== window && query.get('inline') === '1') {
            parent.postMessage({ type: 'duna:bytes', value: receivedBytes }, location.origin)
          } else {
            $('loadText').textContent = 'Loading Budapest… ' + (receivedBytes / 1e6).toFixed(1) + ' MB'
          }
        }
        controller.enqueue(chunk)
      },
    })
  )
  return new Response(body)
}
async function getFile(name) {
  const response = await fetchScene(hosted(name))
  if (!response.ok) throw Error('Missing asset ' + name + ' (' + response.status + ')')
  return response
}
// Keep at most three cacheable transfers in flight. The decompressor
// reads one byte stream in order, independent of HTTP response ordering.
function cityStream() {
  const parts = compactCity ? assetsURL.compact : assetsURL.city,
    waiting = []
  let next = 0
  // Large transfers can evict each other from a browser's HTTP cache.
  // Persist just the content-addressed city chunks when storage is available.
  const storage = (async () => {
    try {
      const cache = await (window.frameElement?.dunaMeshCache ||
        caches.open('duna-mesh-v1:' + new URL('.', location.href).pathname))
      // Both variants share the cache when readers switch detail levels.
      const keep = new Set(
        [...assetsURL.compact, ...assetsURL.city].map((p) => new URL(p, location.href).href)
      )
      for (const request of await cache.keys()) if (!keep.has(request.url)) await cache.delete(request)
      return cache
    } catch {
      return null
    }
  })()
  async function readPart(path) {
    path = new URL(path, location.href).href
    const cache = await storage
    let reload = false
    if (cache) {
      const stored = await cache.match(path).catch(() => null)
      if (stored) {
        try {
          const bytes = await stored.arrayBuffer()
          // The parent owns this cache. WebKit's decompressor needs an
          // ArrayBuffer from the current frame when a second pin opens.
          const view = new Uint8Array(bytes)
          const local = bytes instanceof ArrayBuffer ? view : new Uint8Array(view)
          // A damaged chunk would otherwise break every reload. Each file
          // name contains the first eight bytes of its SHA-256 digest.
          const hash = await crypto.subtle.digest('SHA-256', local)
          const id = Array.from(new Uint8Array(hash, 0, 8), (x) => x.toString(16).padStart(2, '0')).join('')
          if (path.endsWith('-' + id + '.bin')) return local
        } catch {
          /* Fall back to the original file if this entry is unavailable. */
        }
        reload = true
      }
    }
    const response = await fetchScene(path, reload ? { cache: 'reload' } : undefined)
    if (!response.ok) throw Error('Missing asset ' + path)
    const data = await response.arrayBuffer()
    if (cache) await cache.put(path, new Response(data)).catch(() => {})
    return new Uint8Array(data)
  }
  function schedule() {
    if (next === parts.length) return
    waiting.push(readPart(parts[next++]).catch((error) => ({ error })))
  }
  for (let i = 0; i < 3; i++) schedule()
  return new ReadableStream({
    async pull(controller) {
      const part = await waiting.shift()
      if (part.error) {
        controller.error(part.error)
        return
      }
      controller.enqueue(part)
      schedule()
      if (!waiting.length) controller.close()
    },
  })
}
async function assetBytes(name) {
  return new Uint8Array(await (await getFile(name)).arrayBuffer())
}
async function decode(name, n) {
  const stream = (await getFile(name)).body
  const source = stream.pipeThrough(new DecompressionStream('gzip'))
  if (!n) return new Uint8Array(await new Response(source).arrayBuffer())
  const data = new Uint8Array(n),
    r = source.getReader()
  let offset = 0
  while (true) {
    const { done, value } = await r.read()
    if (done) break
    data.set(value, offset)
    offset += value.byteLength
  }
  if (offset !== n) throw Error('Incomplete ' + name + ' data')
  return data
}
// compact.cpp writes up to 32766 indices per block, with a uint16 vertex
// count, two index byte planes and twenty vertex byte planes. Stream into
// final upload arrays, keeping only one block of decompressed scratch space.
// The compact city keeps every triangle of the full one. Repeated shapes are
// copies (moved, turned or mirrored), other corners are predicted from their
// neighbours, and leaf cards come from a small model. Positions sit on a grid
// of 1/256 m across and 1/1024 m up. Groups of eight mesh blocks share 25
// byte sections.
async function decodeCompact(stream, count, vertices, device = null) {
  const block = 32766,
    group = 8,
    sections = 25,
    head = 4 * (group + sections),
    length = 20 * vertices
  const bases = new Uint32Array(Math.ceil(count / block))
  let mapping = null
  if (device) {
    try {
      const verts = device.createBuffer({
        size: length,
        usage: GPUBufferUsage.VERTEX,
        mappedAtCreation: true,
      })
      const elements = device.createBuffer({
        size: Math.ceil(count / 2) * 4,
        usage: GPUBufferUsage.INDEX,
        mappedAtCreation: true,
      })
      mapping = { device, verts, elements, v: verts.getMappedRange(), i: elements.getMappedRange() }
    } catch (e) {
      console.warn('Using a staged upload', e.message)
    }
  }
  const city = new Uint8Array(mapping?.v ?? new ArrayBuffer(length)),
    pos = new Float32Array(city.buffer),
    words = new Uint32Array(city.buffer),
    signed = new Int8Array(city.buffer)
  const indices = new Uint16Array(mapping?.i ?? new ArrayBuffer(count * 2), 0, count)
  const single = [1, 2, 3, 4, 5, 6, 8, 12, 16, 24],
    pairs = []
  for (let a = 1; a <= 8; a++)
    for (let b = a + 1; b <= 8; b++)
      for (let c = 1; c <= 8; c++) if (c !== a && c !== b) pairs.push([5 * a, 5 * b, 5 * c])
  const s8 = (x) => (x << 24) >> 24,
    cap = (x) => Math.max(-127, Math.min(127, x))
  let buf = new Uint8Array(1 << 21),
    at = []
  const varint = (k) => {
    let v = 0,
      m = 1,
      x
    do {
      x = buf[at[k]++]
      v += (x & 127) * m
      m *= 128
    } while (x > 127)
    return v
  }
  const delta = (k) => {
    const v = varint(k)
    return v % 2 ? -(v + 1) / 2 : v / 2
  }
  const byte = (k) => buf[at[k]++],
    u24 = (k) => byte(k) | (byte(k) << 8) | (byte(k) << 16)
  let anchorX = 0,
    anchorY = 0,
    anchorZ = 0,
    leafX = 0,
    leafY = 0,
    leafZ = 0,
    done = 0,
    base = 0
  function copy(v, n, ops) {
    const src = u24(1),
      turn = u24(2),
      t = ((turn & 65535) - 32768) / 65536,
      k = 1 + t * t,
      flip = turn >>> 18 ? -1 : 1
    let c = (1 - t * t) / k,
      s = (2 * t) / k
    for (let q = (turn >>> 16) & 3; q; q--) [c, s] = [-s, c]
    if (src >= v) throw Error('Invalid mesh copy')
    anchorX += delta(3)
    anchorY += delta(4)
    anchorZ += delta(5)
    const X = anchorX / 256,
      Y = anchorY / 1024,
      Z = anchorZ / 256,
      sx = pos[5 * src],
      sy = pos[5 * src + 1],
      sz = pos[5 * src + 2]
    for (let i = 0, a = 5 * src, d = 5 * v; i < n; i++, a += 5, d += 5) {
      const x = pos[a] - sx,
        z = flip * (pos[a + 2] - sz)
      pos[d] = Math.floor((X + x * c - z * s) * 256 + 0.5) / 256
      pos[d + 1] = Y + (pos[a + 1] - sy)
      pos[d + 2] = Math.floor((Z + x * s + z * c) * 256 + 0.5) / 256
    }
    ops.push(1, v, n, src, c, s, flip)
  }
  function corners(v, n, lo, ops) {
    for (let i = v, d = 5 * v; i < v + n; i++, d += 5) {
      const m = byte(6)
      let x = 0,
        y = 0,
        z = 0
      if (m < 49) {
        if (!m || m > i - lo) throw Error('Invalid mesh corner')
        const a = d - 5 * m
        pos[d] = pos[a]
        pos[d + 1] = pos[a + 1]
        pos[d + 2] = pos[a + 2]
        continue
      }
      if (m > 59) {
        const [p, q, r] = pairs[m - 60]
        x = pos[d - p] + pos[d - q] - pos[d - r]
        y = pos[d - p + 1] + pos[d - q + 1] - pos[d - r + 1]
        z = pos[d - p + 2] + pos[d - q + 2] - pos[d - r + 2]
      } else if (i > lo) {
        const a = d - 5 * single[m - 49]
        x = pos[a]
        y = pos[a + 1]
        z = pos[a + 2]
      }
      pos[d] = x + delta(7) / 256
      pos[d + 1] = y + delta(8) / 1024
      pos[d + 2] = z + delta(9) / 256
    }
    anchorX = pos[5 * v] * 256
    anchorY = pos[5 * v + 1] * 1024
    anchorZ = pos[5 * v + 2] * 256
    ops.push(0, v, n, 0, 0, 0, 0)
  }
  const e = new Int8Array(6)
  function leaves(v, n) {
    const first = v
    for (let i = 0; i < n; i++, v += 4) {
      const step = 2 ** (byte(20) - 16)
      leafX = (Math.round(leafX / step) + delta(17)) * step
      leafY = (Math.round(leafY / step) + delta(18)) * step
      leafZ = (Math.round(leafZ / step) + delta(19)) * step
      for (let k = 0; k < 6; k++) e[k] = byte(21)
      const nx = s8(byte(22)) * 8,
        ny = s8(byte(22)) * 8,
        nz = s8(byte(22)) * 8,
        gain = byte(22),
        g = (gain >> 4) - 3,
        h = (gain & 15) - 3
      const red = byte(23) * 4,
        green = byte(23) * 4,
        blue = byte(23) * 4,
        across = s8(byte(23)),
        rise = s8(byte(23)),
        upRed = rise + s8(byte(23)),
        upBlue = Math.round(rise * 0.48) + s8(byte(23)),
        tag = byte(24)
      const lu = Math.sqrt(e[0] * e[0] + e[1] * e[1] + e[2] * e[2]) || 1,
        lw = Math.sqrt(e[3] * e[3] + e[4] * e[4] + e[5] * e[5]) || 1
      for (let k = 0; k < 4; k++) {
        const u = k === 1 || k === 2 ? 1 : -1,
          w = k < 2 ? 1 : -1,
          d = 5 * (v + k),
          b = 4 * d,
          p = u * g * 10,
          q = w * h * 10
        pos[d] = leafX + u * step * e[0] + w * step * e[3]
        pos[d + 1] = leafY + u * step * e[1] + w * step * e[4]
        pos[d + 2] = leafZ + u * step * e[2] + w * step * e[5]
        const x = nx + p * (e[0] / lu) + q * (e[3] / lw),
          y = ny + p * (e[1] / lu) + q * (e[4] / lw),
          z = nz + p * (e[2] / lu) + q * (e[5] / lw),
          l = Math.sqrt(x * x + y * y + z * z) || 1
        signed[b + 12] = Math.round((x / l) * 127)
        signed[b + 13] = Math.round((y / l) * 127)
        signed[b + 14] = Math.round((z / l) * 127)
        city[b + 15] = tag
        const paint = (x) => Math.max(0, Math.min(255, Math.round(x)))
        city[b + 16] = paint(red + 2 * (u * across + w * upRed))
        city[b + 17] = paint(green + 2 * (u * across + w * rise))
        city[b + 18] = paint(blue + 2 * (u * across * 0.48 + w * upBlue))
        city[b + 19] = k
      }
    }
    anchorX = Math.round(pos[5 * first] * 256)
    anchorY = Math.round(pos[5 * first + 1] * 1024)
    anchorZ = Math.round(pos[5 * first + 2] * 256)
  }
  function finish(v, n, lo, hi) {
    for (let i = v, b = 20 * v; i < v + n; i++, b += 20) {
      const m = byte(10)
      if (!m) {
        for (let k = 12; k < 15; k++) signed[b + k] = s8(byte(11)) * 3
      } else if (m < 201) {
        const a = b - 20 * m
        if (a < 20 * lo) throw Error('Invalid mesh normal')
        city[b + 12] = city[a + 12]
        city[b + 13] = city[a + 13]
        city[b + 14] = city[a + 14]
      } else {
        if (i + 2 >= hi) throw Error('Invalid mesh normal')
        const a = 5 * i,
          ux = pos[a + 5] - pos[a],
          uy = pos[a + 6] - pos[a + 1],
          uz = pos[a + 7] - pos[a + 2],
          vx = pos[a + 10] - pos[a],
          vy = pos[a + 11] - pos[a + 1],
          vz = pos[a + 12] - pos[a + 2]
        const x = uy * vz - uz * vy,
          y = uz * vx - ux * vz,
          z = ux * vy - uy * vx,
          l = Math.sqrt(x * x + y * y + z * z) || 1,
          side = m % 2 ? 1 : -1
        signed[b + 12] = side * Math.floor((x / l) * 127 + 0.5)
        signed[b + 13] = side * Math.floor((y / l) * 127 + 0.5)
        signed[b + 14] = side * Math.floor((z / l) * 127 + 0.5)
        if (m > 202) for (let k = 12; k < 15; k++) signed[b + k] += delta(11)
      }
      city[b + 15] = byte(12)
      const c = byte(13)
      if (c) {
        if (c > i - lo) throw Error('Invalid mesh colour')
        words[5 * i + 4] = words[5 * (i - c) + 4]
      } else {
        city[b + 16] = byte(14)
        city[b + 17] = byte(14)
        city[b + 18] = byte(14)
      }
      city[b + 19] = byte(15)
    }
  }
  function unpack() {
    const h = new DataView(buf.buffer, 0, head)
    let off = head
    at = []
    for (let k = 0; k < sections; k++) {
      at.push(off)
      off += h.getUint32(4 * (group + k), true)
    }
    for (let g = 0; g < group && done < count; g++) {
      const u = h.getUint32(4 * g, true),
        lo = base,
        hi = base + u,
        ops = []
      if (!u || u > 65535 || hi > vertices) throw Error('Invalid mesh block')
      for (let v = lo; v < hi; ) {
        const op = varint(0),
          kind = op % 3,
          n = (op - kind) / 3
        if (!n || v + (kind === 2 ? 4 * n : n) > hi) throw Error('Invalid mesh run')
        if (kind === 2) {
          leaves(v, n)
          v += 4 * n
        } else {
          if (kind) copy(v, n, ops)
          else corners(v, n, lo, ops)
          v += n
        }
      }
      // Normals and colours follow once every corner of the block is placed.
      for (let o = 0; o < ops.length; o += 7) {
        const v = ops[o + 1],
          n = ops[o + 2]
        if (!ops[o]) {
          finish(v, n, lo, hi)
          continue
        }
        const c = ops[o + 4],
          s = ops[o + 5],
          flip = ops[o + 6]
        for (let i = 0, a = 20 * ops[o + 3], b = 20 * v; i < n; i++, a += 20, b += 20) {
          const x = signed[a + 12],
            z = flip * signed[a + 14]
          signed[b + 12] = cap(Math.floor(x * c - z * s + 0.5))
          signed[b + 13] = signed[a + 13]
          signed[b + 14] = cap(Math.floor(x * s + z * c + 0.5))
          city[b + 15] = city[a + 15]
          words[b / 4 + 4] = words[a / 4 + 4]
        }
      }
      const n = Math.min(block, count - done)
      for (let i = 0, next = 0; i < n; i++) {
        const x = next - varint(16)
        if (x < 0 || x >= u) throw Error('Invalid mesh index')
        indices[done + i] = x
        if (x === next) next++
      }
      bases[done / block] = base
      done += n
      base = hi
    }
    progress(20 + (54 * done) / count)
  }
  const reader = stream.pipeThrough(new DecompressionStream('gzip')).getReader()
  let filled = 0,
    need = head
  for (;;) {
    const { done: end, value } = await reader.read()
    if (end) break
    let offset = 0
    while (offset < value.length) {
      if (done === count) throw Error('Invalid mesh length')
      const take = Math.min(need - filled, value.length - offset)
      buf.set(value.subarray(offset, offset + take), filled)
      offset += take
      filled += take
      if (filled < need) break
      if (need === head) {
        const h = new DataView(buf.buffer, 0, head)
        for (let k = 0; k < sections; k++) need += h.getUint32(4 * (group + k), true)
        if (need > 1 << 26) throw Error('Invalid mesh block')
        if (need > buf.length) {
          const more = new Uint8Array(need)
          more.set(buf.subarray(0, filled))
          buf = more
        }
        if (filled < need) continue
      }
      unpack()
      filled = 0
      need = head
    }
  }
  if (done !== count || base !== vertices || filled) throw Error('Incomplete mesh')
  return { city, indices, geometry: { bases, block }, mapping }
}

async function decodeCity(stream, count, size, device = null) {
  const block = 32766
  const length = size - 2 * count - 2 * Math.ceil(count / block) // gzip ISIZE
  if (!(length > 0 && length <= 20 * count && length % 20 === 0)) throw Error('Invalid mesh length')
  // A block always ends after a complete triangle. Draw with its base
  // vertex so that even the largest city uses 16-bit element references.
  const bases = new Uint32Array(Math.ceil(count / block))
  let mapping = null
  if (device) {
    try {
      const verts = device.createBuffer({
        size: length,
        usage: GPUBufferUsage.VERTEX,
        mappedAtCreation: true,
      })
      const elements = device.createBuffer({
        size: Math.ceil(count / 2) * 4,
        usage: GPUBufferUsage.INDEX,
        mappedAtCreation: true,
      })
      mapping = { device, verts, elements, v: verts.getMappedRange(), i: elements.getMappedRange() }
    } catch (e) {
      console.warn('Using a staged upload', e.message)
    }
  }
  const city = new Uint8Array(mapping?.v ?? new ArrayBuffer(length)),
    words = new Uint32Array(city.buffer)
  const indices = new Uint16Array(mapping?.i ?? new ArrayBuffer(count * 2), 0, count)
  const buf = new Uint8Array(2 + 22 * block)
  const reader = stream.pipeThrough(new DecompressionStream('gzip')).getReader()
  let first = 0,
    base = 0,
    filled = 0,
    need = 2
  for (;;) {
    const { done, value } = await reader.read()
    if (done) break
    let offset = 0
    while (offset < value.length) {
      const take = Math.min(need - filled, value.length - offset)
      buf.set(value.subarray(offset, offset + take), filled)
      offset += take
      filled += take
      if (filled < need) break
      const n = Math.min(block, count - first),
        u = buf[0] | (buf[1] << 8)
      if (need === 2) {
        if (!u || u > n || 20 * (base + u) > length) throw Error('Invalid mesh block')
        need = 2 + 2 * n + 20 * u
        continue
      }
      bases[first / block] = base
      let idx = 0
      for (let i = 0; i < n; i++) {
        idx = (idx + buf[2 + i] + (buf[2 + n + i] << 8)) & 65535
        if (idx >= u) throw Error('Invalid mesh index')
        indices[first + i] = idx
      }
      // Assemble one aligned word at a time. Position words are XOR deltas.
      for (let k = 0; k < 5; k++) {
        let src = 2 + 2 * n + 4 * k * u,
          dst = 5 * base + k,
          prev = 0
        const mask = k < 3 ? -1 : 0
        for (let i = 0; i < u; i++, src++, dst += 5) {
          const word = buf[src] | (buf[src + u] << 8) | (buf[src + 2 * u] << 16) | (buf[src + 3 * u] << 24)
          words[dst] = prev = (prev & mask) ^ word
        }
      }
      first += n
      base += u
      filled = 0
      need = 2
      if (((first / block) & 15) === 0) progress(20 + (54 * first) / count)
    }
  }
  if (first !== count || base * 20 !== length || filled) throw Error('Incomplete mesh')
  return { city, indices, geometry: { bases, block }, mapping }
}
function progress(n) {
  document.querySelector('progress').value = n
  if (parent !== window && query.get('inline') === '1') {
    parent.postMessage(
      { type: 'duna:progress', value: Math.round(n) },
      location.protocol === 'file:' ? '*' : location.origin
    )
  }
}
function loadingError(e, message) {
  console.error(e)
  $('load').style.opacity = 1
  $('load').style.display = 'grid'
  $('load').style.pointerEvents = 'auto'
  $('loadText').textContent = message
  $('loadText').style.letterSpacing = 'normal'
  document.querySelector('progress').hidden = true
}
window.addEventListener('duna-lost', (e) => {
  renderer = null
  if ($('load').style.display !== 'none') e.stopImmediatePropagation()
  loadingError(e, 'Lost graphics device. Reload to continue.')
})
city.addEventListener('webglcontextlost', () => window.dispatchEvent(new Event('duna-lost')))
/* Start the offline gallery at a chosen Duna view. The original controls take over immediately. */
function enterCollection() {
  if (query.has('point')) {
    const pair = query.get('point').split(',').map(Number)
    const [x, z] = pair
    if (
      pair.length === 2 &&
      Number.isFinite(x) &&
      Number.isFinite(z) &&
      x >= -2150 &&
      x <= 3210 &&
      z >= -2830 &&
      z <= 3490
    ) {
      const west = x < -150,
        high = west || Math.hypot(x - 250, z - 1290) < 425
      releaseMotion()
      tour(false)
      reset()
      lastChange = time
      surveyIndex = -1
      setHour(16.45)
      mapCamera = [0, [x + (west ? 92 : -62), high ? 341 : 221, z + 135], [x, high ? 74 : 13, z], 46]
      labelView('Budapest', 'City map')
      $('grid')
        .querySelectorAll('button')
        .forEach((b) => b.setAttribute('aria-current', 'false'))
      hide(false)
      awake()
      return
    }
  }

  const q = new URLSearchParams(location.search)
  q.delete('mesh')
  const which = q.get('enter') || (!q.size && !location.hash ? 'hill' : '')
  if (!which) return
  const t = clamp(parseFloat(q.get('at')) || 0, 0, 87)
  const blend = (a, b, x) => (Array.isArray(a) ? a.map((v, i) => blend(v, b[i], x)) : a + (b - a) * x)
  const smooth = (x) => x * x * (3 - 2 * x)
  const camera = (c) => {
    // A vertical phone needs less sky and foreground than the desktop overview.
    const portrait = innerWidth < innerHeight * 0.76
    if (portrait && which === 'hill' && !q.has('at')) c[1][0] -= 63
    mapCamera = [0, ...c, portrait ? 1.01 : 1.46]
  }
  const hill = [[304.5719, 163.305, 1265.3816], [40, 28, 61], 36]
  switch (which) {
    case 'hill': {
      // A plain Explore click should continue the handheld or wide cover.
      if (!q.size && !location.hash) {
        scene(3)
        setHour(8.72)
        time = lastChange = 17.03
        const aspect = innerWidth / innerHeight
        const c =
          aspect <= 0.8 ? [[302, 190, 1247], [-96, -21, 65], 68] : [[265, 212, 1395], [68, 17, 180], 36]
        mapCamera = [0, ...c, Math.min(1.46, aspect)]
        break
      }
      const u = q.has('at') ? clamp(t / 9, 0, 1) : 0.185
      scene(3)
      setHour(17.7)
      time = lastChange = 8.65 + u * 9
      camera(blend([[265, 217, 1395], [172, -103, 204], 47.5], hill, 0.57 * u + 0.43 * (1 - (1 - u) ** 2)))
      break
    }
    case 'clock': {
      const u = clamp(((t - 9) * 30 - 10) / 60, 0, 1)
      scene(3)
      setHour(Math.round(1062 + 102 * smooth(u)) / 60)
      time = lastChange = 8.65 + t
      break
    }
    case 'map': {
      scene(3)
      setHour(query.has('inline') ? 16.45 : 19.4)
      showAtlas(t)
      break
    }
    case 'ride':
      rideTram(2)
      time = 15.3 + clamp(t - 17.5, 0, 5)
      break
    case 'sunset': {
      const u = clamp((t - 49.4) / 5, 0, 1)
      scene(4)
      setHour(18.74)
      time = lastChange = 19.6 + u * 5
      camera(
        blend(
          [[568, 138, 842], [-65, 17, 54], 42],
          [[222, 78, 406], [-220, 32, -107], 39],
          0.7 * u + 0.3 * smooth(u)
        )
      )
      break
    }
    case 'back': {
      const u = clamp((t - 82) / 5, 0, 1)
      scene(3)
      setHour(19.36 + 0.11 * smooth(u))
      time = lastChange = 42 + u * 5
      camera(
        blend(
          [[313, 150, 1242], [9, 19, 62], 31.5],
          [[291, 176, 1300], [69, -16, 76], 37.6],
          1 - (1 - u) ** 1.35
        )
      )
      break
    }
    case 'a38':
      excursion(4)
      break
    case 'kert':
      excursion(5)
      break
  }
}

async function leafPixels() {
  if (!compactTextures) return decode('leaves', 8388608)
  // Restore the original UV footprint and explicit shadow LOD. Mip 1
  // is exactly the reduced atlas in both renderers.
  const mip = new Uint32Array((await decode('leaves', 1024 * 512 * 4)).buffer)
  const rgba = new Uint32Array(2048 * 1024)
  for (let y = 0; y < 512; y++) {
    let k = y * 4096
    for (let x = 0; x < 1024; x++, k += 2) rgba[k] = rgba[k + 1] = mip[y * 1024 + x]
    rgba.copyWithin(k, k - 2048, k)
  }
  return new Uint8Array(rgba.buffer)
}
async function roadPixels() {
  if (!compactTextures) return decode('roads', 2048 * 2304 * 2)
  // All 4x4 tiles fit on dictionary row zero. Expand X indices to RG8.
  const n = 2048 * 2048,
    packed = await decode('roads', n + 4096)
  const rg = new Uint8Array(2048 * 2304 * 2)
  for (let i = 0; i < n; i++) rg[2 * i] = packed[i]
  rg.set(packed.subarray(n), 2 * n)
  return rg
}

async function loadAssets() {
  progress(19)
  const image = async (tag) => createImageBitmap(new Blob([await assetBytes(tag)], { type: 'image/jpeg' }))
  const gpu = openGPU().catch(() => null)
  const cityData = cityStream()
  const mesh = Promise.all([decode('meta'), cityData, gpu]).then(([data, file, device]) => {
    meta = JSON.parse(new TextDecoder().decode(data))
    if (compactCity) return decodeCompact(file, meta.count, assetsURL.compactVertices, device)
    return decodeCity(file, meta.count, assetsURL.cityStreamSize, device)
  })
  const [device, day, dusk, leaves, roads, signs, meshData, folk] = await Promise.all([
    gpu,
    image('day'),
    image('dusk'),
    leafPixels(),
    roadPixels(),
    decode('signs', 768 * 960),
    mesh,
    decode('folk'),
  ])
  return { device, day, dusk, leaves, roads, signs, folk, meta, ...meshData }
}
async function boot(assets) {
  progress(75)
  configure()
  // Capture positions before the GPU unmaps this mesh, only for the paired viewer.
  const paired =
    query.get('paired') === '1' && window.frameElement?.hasAttribute('data-paired')
      ? (await import('../wire/draw.js')).prepare(assets, false)
      : null
  try {
    if (!assets.device) throw Error('Use alternate driver')
    renderer = await makeGPU(city, assets)
  } catch (e) {
    console.warn('Selecting WebGL 2', e.message)
    renderer = await makeGL(city, assets)
    assets.device?.destroy()
  }
  assets.day.close()
  assets.dusk.close()
  assets.city =
    assets.indices =
    assets.roads =
    assets.leaves =
    assets.signs =
    assets.mapping =
    assets.folk =
      null
  if (paired) {
    paired(renderer)
    return
  }
  $('engine').textContent = renderer.name
  root.dataset.driver = renderer.name
  enterCollection()
  progress(100)
  if (
    query.get('film') === 'parliament' ||
    location.hash === '#parliament-film' ||
    (location.hash.startsWith('#parliament-') && Object.hasOwn(crossingLenses, location.hash.slice(12)))
  )
    startFilm(true, true)
  tick(performance.now())
  requestAnimationFrame(() => {
    if (!renderer) return
    $('load').style.opacity = 0
    $('load').style.pointerEvents = 'none'
    setTimeout(() => {
      if (renderer) $('load').style.display = 'none'
    }, 205)
  })
}
loadAssets()
  .then(boot, (e) => loadingError(e, 'Couldn’t load the city data. Check the connection and reload.'))
  .catch((e) =>
    loadingError(
      e,
      'This view needs hardware graphics. Try opening the file in a current version of Chrome or Safari.'
    )
  )

const showAtlas = (() => {
  const modal = $('atlas'),
    canvas = $('atlasCanvas'),
    plot = $('atlasPlot'),
    ctx = canvas.getContext('2d', { alpha: false })
  const trigger = $('atlasOpen')
  const list = $('atlasList'),
    choice = $('atlasChoice')
  const district = [
    '',
    'Várkerület',
    'II',
    'Óbuda-Békásmegyer',
    'Újpest',
    'Belváros-Lipótváros',
    'Terézváros',
    'Erzsébetváros',
    'Józsefváros',
    'Ferencváros',
    'Kőbánya',
    'Újbuda',
    'Hegyvidék',
    'XIII',
    'Zugló',
    'Rákospalota',
    'XVI',
    'Rákosmente',
    'Pestszentlőrinc',
    'Kispest',
    'Pesterzsébet',
    'Csepel',
    'Budafok-Tétény',
    'Soroksár',
  ]
  const roman =
    'I II III IV V VI VII VIII IX X XI XII XIII XIV XV XVI XVII XVIII XIX XX XXI XXII XXIII'.split(' ')
  const centers = [
    [-621, 242],
    [-4633, -3568],
    [-1350, -7598],
    [4010, -8820],
    [549, -500],
    [2130, -1480],
    [2673, -608],
    [3055, 1180],
    [3547, 3140],
    [8334, 2140],
    [-1384, 4261],
    [-4744, -53],
    [2214, -4027],
    [5620, -2497],
    [7312, -7093],
    [12320, -2645],
    [16310, 3161],
    [11585, 8254],
    [6854, 5558],
    [5631, 7380],
    [1730, 8518],
    [-3269, 10262],
    [7862, 12263],
  ]
  const cap = (v, a, b) => Math.max(a, Math.min(b, v))
  let data,
    W,
    H,
    scale,
    cx,
    cy,
    pixel,
    loading = false,
    entryTime = 0,
    queued = false,
    hot = -1,
    hits = [],
    overview = false
  const point = ([x, y]) => [W * 0.5 + (x - cx) * scale, H * 0.5 + (y - cy) * scale]
  const base = document.createElement('canvas'),
    g = base.getContext('2d', { alpha: false })
  const queryInput = $('atlasQuery'),
    results = $('atlasResults')
  const normalized = (str) =>
    str
      .normalize('NFD')
      .replace(/[\u0300-\u036f]/g, '')
      .toLowerCase()
      .replace(/[^a-z0-9]+/g, ' ')
      .trim()
  let catalog = [],
    match = [],
    cursor = 0,
    selection
  let lineNo = 0
  const lineChoices = [...$('tramLines').querySelectorAll('button')]
  function route(number, fitRoute) {
    if (!data) return
    lineNo = number
    lineChoices.forEach((b) => b.setAttribute('aria-pressed', String(+b.dataset.line === number)))
    if (number && fitRoute) {
      const line = data.trams.find((l) => l.route === number).line
      const x = line.map((q) => q[0]),
        z = line.map((q) => q[1])
      const w = Math.max(...x) - Math.min(...x),
        h = Math.max(...z) - Math.min(...z)
      cx = (Math.min(...x) + Math.max(...x)) / 2
      cy = (Math.min(...z) + Math.max(...z)) / 2
      // Leave both termini visible above the tram selector, including 44px touch targets.
      const top = 74
      const bottom = Math.max(top, H - $('tramLines').offsetTop + 16)
      scale = Math.min(Math.max(1, W - 90) / w, Math.max(H * 0.35, H - top - bottom) / h)
      cy += (bottom - top) / (2 * scale)
      overview = false
      selection = null
      results.hidden = true
      queryInput.value = ''
    }
    nav()
  }
  lineChoices.forEach(
    (b) => (b.onclick = () => route(+b.dataset.line === lineNo ? 0 : +b.dataset.line, true))
  )
  function prepare(meta) {
    function add(title, where, xy, id, alias = '') {
      catalog.push({ title, where, xy, id, key: normalized(title), alt: normalized(alias + ' ' + where) })
    }
    const aliases = [
      'Országház orszaggyules',
      'Széchenyi lánchíd',
      'Budavári Palota',
      'Gellért-hegy Szabadság-szobor',
      'Duna',
      'Pesti rakpart',
      'Szabadság híd',
      'Halászbástya',
      'Margit híd',
      'Margitsziget',
      'Budapesti Műszaki és Gazdaságtudományi Egyetem',
      'Eötvös Loránd',
      'A38',
      'Szent István-bazilika',
      'Budapesti Corvinus Egyetem',
      'Várhegy',
      'Citadella',
      'Petőfi híd',
      'Fővám tér',
      'Gellért Gyógyfürdő',
    ]
    meta.pins.forEach((xy, id) => add(names[id], 'View ' + (id + 1), xy, id, aliases[id] || ''))
    const transit = new Set()
    for (const trip of meta.trams)
      for (const [name, x, y] of trip.stops) {
        if (transit.has(name + trip.route)) continue
        transit.add(name + trip.route)
        add(name, 'Tram ' + trip.route, [x, y], null, 'villamos ' + trip.route + ' ' + name)
      }
    const lang = [
      'Nagyvásárcsarnok',
      'Szent Gellért',
      'Budavári Sikló',
      '',
      'Erzsébet híd',
      'Mátyás-templom',
      '',
      'Kiskirálylány',
    ]
    Object.entries(meta.labels).forEach(([name, xy], i) => add(name, 'Landmark', xy, null, lang[i]))
    for (const [name, d, spots] of meta.roads) add(name, roman[d - 1] + ' · district', spots[0], null)
  }
  function showMatches() {
    const term = normalized(queryInput.value)
    cursor = 0
    match = []
    results.replaceChildren()
    if (!term || !data) {
      results.hidden = true
      selection = null
      annotate()
      return
    }
    match = catalog.filter((c) => c.key.includes(term) || c.alt.includes(term))
    function rank({ key, alt }) {
      return key === term || alt === term ? 0 : key.startsWith(term) || alt.startsWith(term) ? 1 : 2
    }
    match.sort((a, b) => rank(a) - rank(b) || a.key.length - b.key.length)
    match = match.slice(0, 8)
    match.forEach(({ title, where }, i) => {
      const b = document.createElement('button'),
        small = document.createElement('small')
      small.textContent = where
      b.append(title, small)
      b.classList.toggle('active', i === 0)
      b.onpointerdown = (e) => e.preventDefault()
      b.onclick = () => choose(i)
      results.append(b)
    })
    if (!match.length) {
      const p = document.createElement('p')
      p.textContent = 'No streets or landmarks found'
      results.append(p)
    }
    results.hidden = false
  }
  function choose(i) {
    if (!match[i]) return
    selection = match[i]
    if (selection.where.startsWith('Tram ')) route(Number(selection.where.slice(5)), false)
    queryInput.value = selection.title
    results.hidden = true
    queryInput.blur()
    cx = selection.xy[0]
    cy = selection.xy[1]
    scale = Math.max(0.88, scale)
    overview = false
    nav()
  }
  queryInput.oninput = showMatches
  queryInput.onfocus = showMatches
  queryInput.onkeydown = (e) => {
    if (e.key === 'Escape') {
      e.preventDefault()
      e.stopPropagation()
      results.hidden = true
      queryInput.blur()
    } else if (results.hidden) return
    else if (e.key === 'Enter') {
      e.preventDefault()
      choose(cursor)
    } else if (['ArrowUp', 'ArrowDown'].includes(e.key) && match.length) {
      e.preventDefault()
      cursor = (cursor + (e.key === 'ArrowDown' ? 1 : -1) + match.length) % match.length
      Array.from(results.children).forEach((b, i) => b.classList.toggle('active', cursor === i))
      results.children[cursor].scrollIntoView({ block: 'nearest' })
    }
  }
  modal.addEventListener('pointerdown', (e) => {
    if (!$('atlasSearch').contains(e.target)) results.hidden = true
  })
  const nav = () => {
    if (!queued && modal.open) {
      queued = true
      requestAnimationFrame(() => {
        queued = false
        if (modal.open && data) draw()
      })
    }
  }
  const fit = (city) => {
    selection = null
    queryInput.value = ''
    results.hidden = true
    overview = city
    cx = city ? 5870 : 422
    cy = city ? 1560 : 419
    scale = city ? Math.min(W / 35500, H / 33300) : Math.min(W / 3540, H / 6040)
    nav()
  }
  function resize() {
    if (!modal.open) return
    const oldW = W,
      oldH = H
    W = Math.max(1, plot.clientWidth)
    H = Math.max(1, plot.clientHeight)
    pixel = Math.min(devicePixelRatio, 2)
    // Reframe the district overview on rotation. Preserve hand-zoomed maps.
    if (oldW && oldH && !selection && !lineNo) {
      const full = (w, h) => (overview ? Math.min(w / 35500, h / 33300) : Math.min(w / 3540, h / 6040))
      if (Math.abs(scale - full(oldW, oldH)) < 1e-6) scale = full(W, H)
    }
    canvas.width = base.width = Math.round(W * pixel)
    canvas.height = base.height = Math.round(H * pixel)
    nav()
  }
  // Pack paths by neighbourhood. Long paths are always culled by their own bounds.
  async function load() {
    const raw = await decode('atlas'),
      dv = new DataView(raw.buffer, raw.byteOffset, raw.length)
    const n = dv.getUint32(0, true),
      meta = JSON.parse(new TextDecoder().decode(raw.subarray(4, 4 + n)))
    let off = 4 + Math.ceil(n / 4) * 4
    if (new TextDecoder().decode(raw.subarray(off, off + 8)) !== 'DUNAOSM3') throw Error('Atlas data')
    off += 8
    const layers = [],
      read = () => {
        const v = dv.getUint32(off, true)
        off += 4
        return v
      }
    const density = document.createElement('canvas')
    density.width = 2300
    density.height = 2330
    const dots = density.getContext('2d'),
      pixels = dots.createImageData(2300, 2330)
    for (let layer = 0; layer < 12; layer++) {
      const groups = new Map(),
        total = read()
      for (let j = 0; j < total; j++) {
        read()
        const size = read(),
          p = new Int16Array(raw.buffer, raw.byteOffset + off, size * 2)
        off += size * 4
        if (layer === 11) {
          for (let i = 0; i < p.length; i += 2) {
            const x = (p[i] + 13600) >> 4,
              y = (p[i + 1] + 16000) >> 4
            if (x < 0 || x >= 2300 || y < 0 || y >= 2330) continue
            const k = 4 * (y * 2300 + x)
            pixels.data[k] = 162
            pixels.data[k + 1] = 148
            pixels.data[k + 2] = 129
            pixels.data[k + 3] += 95
          }
          continue
        }
        let x0 = p[0],
          x1 = x0,
          y0 = p[1],
          y1 = y0
        for (let i = 2; i < p.length; i += 2) {
          x0 = Math.min(x0, p[i])
          x1 = Math.max(x1, p[i])
          y0 = Math.min(y0, p[i + 1])
          y1 = Math.max(y1, p[i + 1])
        }
        const span = Math.max(x1 - x0, y1 - y0),
          small = span < 72
        const key =
          span > 900 ? -1 - j : (((x0 + 32768) >> 9) * 128 + ((y0 + 32768) >> 9)) * 2 + Number(small)
        let group = groups.get(key)
        if (!group) {
          group = { path: new Path2D(), x0, x1, y0, y1, small }
          groups.set(key, group)
        }
        const path = group.path
        path.moveTo(p[0], p[1])
        for (let i = 2; i < p.length; i += 2) path.lineTo(p[i], p[i + 1])
        if (layer < 3 || layer > 6) path.closePath()
        group.x0 = Math.min(group.x0, x0)
        group.x1 = Math.max(group.x1, x1)
        group.y0 = Math.min(group.y0, y0)
        group.y1 = Math.max(group.y1, y1)
      }
      layers.push([...groups.values()])
    }
    if (off !== raw.length || meta.pins.length !== names.length) throw Error('Atlas format')
    prepare(meta)
    dots.putImageData(pixels, 0, 0)
    return { ...meta, layers, density }
  }
  function draw() {
    const S = scale * pixel
    g.setTransform(S, 0, 0, S, W * 0.5 * pixel - cx * S, H * 0.5 * pixel - cy * S)
    g.lineCap = 'round'
    g.lineJoin = 'round'
    const dx = (W * 0.51) / scale,
      dy = (H * 0.51) / scale
    function paint(layer, fill, width = 0, skip = false) {
      g.fillStyle = g.strokeStyle = fill
      g.lineWidth = (width || 1) / scale
      for (const cell of data.layers[layer]) {
        if (
          (skip && cell.small) ||
          cell.x0 > cx + dx ||
          cell.x1 < cx - dx ||
          cell.y0 > cy + dy ||
          cell.y1 < cy - dy
        )
          continue
        if (width) g.stroke(cell.path)
        else g.fill(cell.path)
      }
    }
    g.fillStyle = '#ddd9c9'
    g.fillRect(cx - dx, cy - dy, 2 * dx, 2 * dy)
    paint(9, '#f3ebda')
    g.drawImage(data.density, -13600, -16000, 36800, 37280)
    paint(0, '#bad2ad', 0, scale < 0.033)
    paint(1, '#77b6c2')
    paint(2, '#aecba2')
    if (scale > 0.048) paint(7, '#d5c6b1')
    const large = scale > 0.065
    paint(4, large ? '#fffdf6' : '#fffaf1aa', cap(8 * scale, 0.45, 12), scale < 0.035)
    paint(5, '#fffdf9', cap(12 * scale, 0.7, 20))
    paint(6, '#c5945e', cap(17 * scale, 1.35, 26))
    paint(6, '#f7d49d', cap(15 * scale, 0.87, 25))
    paint(3, '#7669669c', cap(scale * 2, 0.48, 2))
    if (scale > 0.22) {
      g.setLineDash([4 / scale, 3 / scale])
      paint(3, '#fdf5ec', 0.52)
      g.setLineDash([])
    }
    if (scale < 0.1) {
      g.setLineDash([4 / scale, 3 / scale])
      paint(8, '#3853509c', 0.94)
      g.setLineDash([])
    }
    paint(9, '#40675d', 1.75)
    if (lineNo) {
      const lines = data.trams.filter((l) => l.route === lineNo)
      for (const border of [true, false])
        for (const trip of lines) {
          g.beginPath()
          trip.line.forEach(([x, y], i) => (i ? g.lineTo(x, y) : g.moveTo(x, y)))
          g.strokeStyle = border ? '#fffcf5' : '#b14328'
          g.lineWidth = (border ? 6.3 : 3.05) / scale
          g.stroke()
        }
      for (const [name, x, y] of lines[0].stops) {
        g.beginPath()
        g.arc(x, y, 3.9 / scale, 0, 2 * Math.PI)
        g.fillStyle = 'white'
        g.fill()
        g.lineWidth = 1.85 / scale
        g.strokeStyle = '#93361e'
        g.stroke()
      }
    }
    const meters = 10 ** Math.floor(Math.log10(90 / scale))
    const length = [5, 2, 1].find((v) => v * meters * scale <= 90) * meters
    $('atlasMeasure').style.width = length * scale + 'px'
    $('atlasMeasure').textContent = length >= 1000 ? length / 1000 + ' km' : length + ' m'
    $('atlasRiver').setAttribute('aria-pressed', String(!overview))
    $('atlasCity').setAttribute('aria-pressed', String(overview))
    annotate()
  }
  function annotate() {
    if (!data || !modal.open) return
    ctx.setTransform(1, 0, 0, 1, 0, 0)
    ctx.drawImage(base, 0, 0)
    ctx.setTransform(pixel, 0, 0, pixel, 0, 0)
    ctx.textAlign = 'center'
    ctx.textBaseline = 'middle'
    ctx.lineJoin = 'round'
    const occupied = [
      [W - 65, 0, W, 82],
      [W - 67, H - 152, W, H],
      [0, H - 31, W, H],
    ]
    const free = ([x, y, r, b]) =>
      x > 3 &&
      y > 3 &&
      r < W - 3 &&
      b < H - 3 &&
      !occupied.some(([l, t, u, v]) => r > l && b > t && x < u && y < v)
    occupied.push([0, 0, $('atlasSearch').offsetWidth + 20, 61])
    const fly = $('atlasFly')
    const inCity =
      selection &&
      selection.xy[0] > -2150 &&
      selection.xy[0] < 3210 &&
      selection.xy[1] > -2830 &&
      selection.xy[1] < 3490
    const train = lineNo && (!selection || selection.where === 'Tram ' + lineNo)
    fly.textContent = train ? 'Follow tram ' + lineNo + ' ↗' : 'View in 3D ↗'
    fly.hidden = !train && (!selection || (!inCity && selection.id === null))
    if (!fly.hidden && selection) {
      const [x, y] = point(selection.xy)
      if (x < 0 || x > W || y < 0 || y > H) fly.hidden = true
    }
    for (const control of [$('tramLines'), fly]) {
      if (control.hidden) continue
      const { offsetLeft: x, offsetTop: y, offsetWidth: w, offsetHeight: h } = control
      occupied.push([x - 4, y - 4, x + w + 4, y + h + 4])
    }
    hits = []
    function text(label, x, y, size, color) {
      ctx.font = '600 ' + size + 'px system-ui'
      let w = ctx.measureText(label).width / 2 + 4
      const box = [x - w, y - size * 0.68, x + w, y + size * 0.68]
      if (!free(box)) return
      occupied.push(box)
      ctx.lineWidth = 3
      ctx.strokeStyle = '#fff8eac9'
      ctx.strokeText(label, x, y)
      ctx.fillStyle = color
      ctx.fillText(label, x, y)
    }
    if (selection && selection.id === null) {
      const [x, y] = point(selection.xy)
      ctx.fillStyle = '#a23924'
      ctx.beginPath()
      ctx.arc(x, y, 6, 0, Math.PI * 2)
      ctx.fill()
      ctx.lineWidth = 2
      ctx.strokeStyle = 'white'
      ctx.stroke()
      if (selection.title !== 'Budapest') text(selection.title, x, y - 22, 14, '#90331d')
      occupied.push([x - 10, y - 10, x + 10, y + 10])
    }
    if (lineNo) {
      const stops = data.trams.find((t) => t.route === lineNo).stops
      for (const k of [...new Set([0, stops.length - 1, ...stops.keys()])]) {
        const [name, a, b] = stops[k],
          [x, y] = point([a, b])
        const size = k === 0 || k === stops.length - 1 ? 13 : 11
        ctx.font = '600 ' + size + 'px system-ui'
        const half = ctx.measureText(name).width * 0.5
        for (const [tx, ty] of [
          [x + half + 11, y],
          [x - half - 11, y],
          [x, y - 15],
          [x, y + 15],
        ]) {
          const count = occupied.length
          text(name, tx, ty, size, '#91351e')
          if (count !== occupied.length) break
        }
      }
    }
    const order = [
      ...new Set([selection?.id, hot, place, 0, 1, 2, 3, 6, 7, 8, 9, 12, 13, 10, 11, ...names.keys()]),
    ].filter((i) => data.pins[i])
    const far = overview && scale < 0.056
    for (const id of order) {
      const focus = id === hot || id === place || id === selection?.id
      if (far || (lineNo && !focus && scale < 0.33) || (!focus && id >= 20 && scale < 0.44)) continue
      const [x, y] = point(data.pins[id])
      if (x < 0 || x > W || y < 0 || y > H) continue
      ctx.font = '600 ' + (W < 550 ? 11 : 12) + 'px system-ui'
      const name = names[id],
        tw = ctx.measureText(name).width
      const left = data.pins[id][0] < 200 || [3, 7, 10, 11, 16, 19].includes(id)
      let found = false
      for (const compact of [false, true]) {
        if (found) break
        const w = compact ? 26 : tw + 40,
          h = 26
        for (const shift of [0, -33, 33, -66, 66, -99, 99]) {
          if (found || (!focus && Math.abs(shift) > 66)) break
          for (const dir of left ? [-1, 1] : [1, -1]) {
            const l = x + (dir < 0 ? -w - 13 : 13),
              t = y - h / 2 + shift
            const box = [l - 2, t - 2, l + w + 2, t + h + 2]
            const stem = [
              Math.min(x, x + dir * 13) - 2,
              Math.min(y, y + shift) - 2,
              Math.max(x, x + dir * 13) + 2,
              Math.max(y, y + shift) + 2,
            ]
            if (
              !free(box) ||
              occupied.some(([l, t, r, b]) => stem[2] > l && stem[3] > t && stem[0] < r && stem[1] < b)
            )
              continue
            occupied.push(stem)
            occupied.push(box)
            hits.push({ box, id })
            const ink = focus ? '#9c3723' : '#173e42'
            ctx.strokeStyle = ink
            ctx.lineWidth = 1.3
            ctx.beginPath()
            ctx.moveTo(x, y)
            ctx.lineTo(l + (dir < 0 ? w : 0), t + h / 2)
            ctx.stroke()
            ctx.fillStyle = ink
            ctx.beginPath()
            ctx.arc(x, y, 4, 0, Math.PI * 2)
            ctx.fill()
            ctx.strokeStyle = '#fff9eb'
            ctx.stroke()
            ctx.beginPath()
            ctx.roundRect(l, t, w, h, 13)
            ctx.fillStyle = focus ? ink : '#fffaf0'
            ctx.fill()
            ctx.strokeStyle = focus ? '#fff9eb' : '#173e4275'
            ctx.lineWidth = 1
            ctx.stroke()
            ctx.beginPath()
            ctx.arc(l + 13, t + 13, 10.6, 0, Math.PI * 2)
            ctx.fillStyle = focus ? '#ffdda1' : ink
            ctx.fill()
            if (!compact) {
              ctx.fillStyle = focus ? '#fffaf0' : ink
              ctx.fillText(name, l + 29 + tw / 2, t + 13)
            }
            ctx.font = 'bold 10px system-ui'
            ctx.fillStyle = focus ? ink : '#fffaf0'
            ctx.fillText(id + 1, l + 13, t + 13.5)
            found = true
            break
          }
        }
      }
    }
    if (scale > 0.24)
      for (const [name, xy] of Object.entries(data.labels))
        text(name.replace('Budapest Castle Hill', 'Castle Hill'), ...point(xy), 11, '#744e39')
    centers.forEach((p, i) => {
      const [x, y] = point(p)
      const label =
        scale > 0.042 && district[i + 1] !== roman[i] ? roman[i] + ' · ' + district[i + 1] : roman[i]
      if (far) {
        const size = scale < 0.016 ? 9 : 11
        ctx.font = 'bold ' + size + 'px system-ui'
        const half = ctx.measureText(roman[i]).width / 2 + 2
        for (let k = 0; k < 60; k++) {
          const a = x + 3.6 * Math.sqrt(k) * Math.cos(2.4 * k),
            b = y + 3.6 * Math.sqrt(k) * Math.sin(2.4 * k)
          const box = [a - half, b - 6, a + half, b + 6]
          if (!free(box)) continue
          occupied.push(box)
          ctx.strokeStyle = '#fff9eb'
          ctx.lineWidth = 3
          ctx.strokeText(roman[i], a, b)
          ctx.fillStyle = '#2a4745'
          ctx.fillText(roman[i], a, b)
          break
        }
      } else text(label, x, y, 12, '#425d55')
    })
    if (scale > 0.103) {
      const used = new Set()
      ctx.save()
      const available = []
      for (const [title, , positions] of data.roads) {
        for (const [a, b, angle, len, level] of positions) {
          if (
            scale < [0.103, 0.18, 0.37][level] ||
            Math.abs(a - cx) * scale > W * 0.5 ||
            Math.abs(b - cy) * scale > H * 0.5
          )
            continue
          available.push([level, -len, title, a, b, angle])
        }
      }
      available.sort((a, b) => a[0] - b[0] || a[1] - b[1])
      for (const [level, len, title, a, b, angle] of available) {
        if (used.has(title) || title === selection?.title) continue
        const [x, y] = point([a, b]),
          r = (angle * Math.PI) / 180
        const size = level === 0 ? 12 : 11
        ctx.font = (level === 0 ? '600 ' : '500 ') + size + 'px system-ui'
        const half = ctx.measureText(title).width * 0.5
        const pad = Math.min(10, 3 / scale),
          wx = Math.abs(Math.cos(r)) * half + pad,
          wy = Math.abs(Math.sin(r)) * half + pad
        if (half > Math.max(17, -len * scale * 1.12)) continue
        const box = [x - wx - 5, y - wy - 7, x + wx + 5, y + wy + 7]
        if (!free(box)) continue
        occupied.push(box)
        used.add(title)
        ctx.save()
        ctx.translate(x, y)
        ctx.rotate(r)
        ctx.lineWidth = 3
        ctx.strokeStyle = '#fff8ebf5'
        ctx.strokeText(title, 0, 0)
        ctx.fillStyle = level === 0 ? '#6d4727' : '#55574f'
        ctx.fillText(title, 0, 0)
        ctx.restore()
      }
      ctx.restore()
    }
  }
  $('atlasFly').onclick = () => {
    if (lineNo && (!selection || selection.where === 'Tram ' + lineNo)) {
      modal.close()
      rideTram(lineNo, selection?.xy)
      return
    }
    if (!selection) return
    if (selection.id !== null) {
      visit(selection.id)
      return
    }
    const [x, z] = selection.xy
    const west = x < -150,
      high = west || Math.hypot(x - 250, z - 1290) < 425
    const y = high ? 74 : 13,
      eye = high ? 341 : 221
    modal.close()
    releaseMotion()
    tour(false)
    reset()
    lastChange = time
    surveyIndex = -1
    mapCamera = [0, [x + (west ? 92 : -62), eye, z + 135], [x, y, z], 46]
    labelView(selection.title, 'City map')
    $('grid')
      .querySelectorAll('button')
      .forEach((b) => b.setAttribute('aria-current', 'false'))
    hide(false)
    awake()
  }
  function visit(id) {
    modal.close()
    setView(id)
    hide(false)
    awake()
  }
  function highlight(id) {
    if (hot === id) return
    list.children[hot]?.classList.remove('hot')
    hot = id
    list.children[hot]?.classList.add('hot')
    annotate()
  }
  names.forEach((name, id) => {
    const b = document.createElement('button'),
      num = document.createElement('span')
    num.textContent = String(id + 1).padStart(2, '0')
    b.append(num, name)
    b.onclick = () => visit(id)
    b.onmouseenter = () => highlight(id)
    b.onmouseleave = () => highlight(-1)
    b.onfocus = () => highlight(id)
    b.onblur = () => highlight(-1)
    list.append(b)
    choice.add(new Option(id + 1 + ' · ' + name, id))
  })
  choice.onchange = () => visit(choice.selectedIndex)
  async function show(at = 0) {
    if (photo || document.querySelector('dialog[open]')) return
    if (film.on) releaseMotion()
    hide(false)
    modal.showModal()
    resize()
    fit(false)
    if (data) route(0, false)
    choice.selectedIndex = place
    Array.from(list.children).forEach((b, i) => b.setAttribute('aria-current', String(place === i)))
    list.children[place]?.scrollIntoView({ block: 'nearest' })
    entryTime = at
    if (loading) return
    if (!data) {
      loading = true
      const status = $('atlasStatus')
      status.textContent = 'Drawing Budapest…'
      try {
        data = await load()
        status.hidden = true
      } catch (e) {
        status.textContent = 'Map unavailable'
        console.error(e)
        return
      } finally {
        loading = false
      }
    }
    if (!modal.open) return
    if (queryInput.value && document.activeElement === queryInput) {
      showMatches()
      nav()
    } else if (entryTime >= 15.1) route(2, true)
    else if (entryTime >= 13.433) fit(true)
    else nav()
  }
  const pointers = new Map()
  modal.addEventListener('close', () => {
    hot = -1
    pointers.clear()
    awake()
  })
  trigger.onclick = () => show()
  $('atlasExit').onclick = () => modal.close()
  $('atlasCity').onclick = () => fit(true)
  $('atlasRiver').onclick = () => fit(false)
  new ResizeObserver(resize).observe(plot)
  function move(x, y, a, b, zoom = 1) {
    const old = scale
    scale = cap(old * zoom, Math.min(W / 37500, H / 37000), 2.8)
    cx = cap(cx + (x - W / 2) / old - (a - W / 2) / scale, -13100, 22400)
    cy = cap(cy + (y - H / 2) / old - (b - H / 2) / scale, -15400, 20600)
    overview = scale < Math.min(W / 7000, H / 10400)
    nav()
  }
  const step = (z) => move(W / 2, H / 2, W / 2, H / 2, z)
  $('atlasIn').onclick = () => step(1.55)
  $('atlasOut').onclick = () => step(1 / 1.55)
  canvas.addEventListener(
    'wheel',
    (e) => {
      e.preventDefault()
      const x = e.offsetX,
        y = e.offsetY
      move(x, y, x, y, Math.exp(cap(-e.deltaY * (e.deltaMode ? 0.035 : 0.0028), -0.55, 0.55)))
    },
    { passive: false }
  )
  function locate(x, y) {
    return hits.find(({ box: [l, t, r, b] }) => x >= l && x <= r && y >= t && y <= b)?.id ?? -1
  }
  function gesture() {
    const [[x, y], [a, b] = [x, y]] = [...pointers.values()]
    return [(x + a) * 0.5, (y + b) * 0.5, Math.max(1, Math.hypot(x - a, y - b))]
  }
  let tap
  canvas.onpointerdown = (e) => {
    if (e.button !== 0) return
    canvas.setPointerCapture(e.pointerId)
    pointers.set(e.pointerId, [e.offsetX, e.offsetY])
    tap = pointers.size === 1 ? [e.offsetX, e.offsetY, locate(e.offsetX, e.offsetY)] : null
    canvas.style.cursor = 'grabbing'
  }
  canvas.onpointermove = (e) => {
    if (!pointers.has(e.pointerId)) {
      if (pointers.size) return
      const id = locate(e.offsetX, e.offsetY)
      canvas.style.cursor = id < 0 ? 'grab' : 'pointer'
      list.children[hot]?.classList.remove('hot')
      hot = id
      list.children[hot]?.classList.add('hot')
      return
    }
    const [x, y, len] = gesture()
    pointers.set(e.pointerId, [e.offsetX, e.offsetY])
    if (tap && Math.hypot(e.offsetX - tap[0], e.offsetY - tap[1]) < 5) return
    tap = null
    const [a, b, next] = gesture()
    move(x, y, a, b, next / len)
  }
  canvas.onpointerleave = () => {
    if (!pointers.size) highlight(-1)
  }
  canvas.onpointerup = (e) => {
    pointers.delete(e.pointerId)
    if (tap && tap[2] >= 0) visit(tap[2])
    else if (tap && data) {
      const xy = [cx + (tap[0] - W * 0.5) / scale, cy + (tap[1] - H * 0.5) / scale]
      let best = null,
        dist = 16
      if (lineNo)
        for (const [name, x, y] of data.trams.find((t) => t.route === lineNo).stops) {
          const d = Math.hypot(xy[0] - x, xy[1] - y) * scale
          if (d < dist) {
            best = { title: name, where: 'Tram ' + lineNo, xy: [x, y], id: null }
            dist = d
          }
        }
      selection = best || { title: 'Budapest', xy, id: null }
      queryInput.value = best?.title || ''
      annotate()
    }
    tap = null
    canvas.style.cursor = 'grab'
  }
  canvas.onpointercancel = canvas.onlostpointercapture = (e) => {
    pointers.delete(e.pointerId)
    tap = null
  }
  window.addEventListener('keydown', (e) => {
    if (e.metaKey || e.altKey || e.ctrlKey || e.target.matches('input,textarea')) return
    if (e.key.toLowerCase() === 'g' && !e.repeat) {
      if (modal.open) modal.close()
      else show()
      e.preventDefault()
      return
    }
    if (!modal.open || e.target.matches('select')) return
    const delta = { ArrowRight: [-65, 0], ArrowLeft: [65, 0], ArrowDown: [0, -65], ArrowUp: [0, 65] }[e.key]
    if (delta) move(0, 0, ...delta)
    else if (e.key === '+' || e.key === '=') step(1.45)
    else if (e.key === '-') step(1 / 1.45)
    else return
    e.preventDefault()
  })
  return show
})()
