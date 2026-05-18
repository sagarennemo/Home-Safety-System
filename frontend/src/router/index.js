import { createRouter, createWebHistory } from 'vue-router'
import Login from '../pages/LogIn.vue'
import Home from '../pages/Home.vue'
import Settings from '../pages/Settings.vue'
import SignUp from '../pages/SignUp.vue'

const router = createRouter({
  history: createWebHistory(import.meta.env.BASE_URL),
  routes: [
    { path: '/', name: 'Login', component: Login },
    { path: '/signup', name: 'Signup', component: SignUp },
    { path: '/home', name: 'Home', component: Home },
    { path: '/settings', name: 'Settings', component: Settings },
  ],
})

export default router
