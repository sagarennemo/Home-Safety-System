import { createRouter, createWebHistory } from 'vue-router'
import Login from '../pages/LogIn.vue'
import Home from '../pages/Home.vue'

const router = createRouter({
  history: createWebHistory(import.meta.env.BASE_URL),
  routes: [
    { path: '/', name: 'Login', component: Login },
    { path: '/home', name: 'Home', component: Home },
  ],
})

export default router
