import React from "react";
import { renderToString as renderReact } from "react-dom/server";
import { createSSRApp, h } from "vue";
import { renderToString as renderVue } from "@vue/server-renderer";

const reactMarkup = renderReact(React.createElement("div", null, "Hello React"));
const vueMarkup = await renderVue(createSSRApp({ render: () => h("div", "Hello Vue") }));

console.log(`React: ${reactMarkup}`);
console.log(`Vue: ${vueMarkup}`);
